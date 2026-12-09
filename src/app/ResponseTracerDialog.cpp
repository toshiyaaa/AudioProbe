// SPDX-License-Identifier: GPL-3.0-only
#include "app/ResponseTracerDialog.h"

#include "app/HelpButton.h"
#include "app/HelpTexts.h"
#include "app/ResponseEditor.h"
#include "app/Theme.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QSettings>
#include <QSlider>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace {
// Makes a data sheet picture readable on the dark editor: the paper
// disappears, lines become bright. `strength` 0..100 hides faint marks
// (grid, text) more and more.
QImage enhance(const QImage &src, int strength)
{
    QImage in = src.convertToFormat(QImage::Format_RGB32);
    QImage out(in.size(), QImage::Format_ARGB32);
    const int threshold = 20 + strength * 160 / 100;  // ink below this is dropped
    for (int y = 0; y < in.height(); ++y) {
        const QRgb *s = reinterpret_cast<const QRgb *>(in.constScanLine(y));
        QRgb *d = reinterpret_cast<QRgb *>(out.scanLine(y));
        for (int x = 0; x < in.width(); ++x) {
            const int r = qRed(s[x]), g = qGreen(s[x]), b = qBlue(s[x]);
            const int lum = (r * 299 + g * 587 + b * 114) / 1000;
            const int sat = std::max({r, g, b}) - std::min({r, g, b});
            const int ink = std::max(255 - lum, sat);
            int a = ink <= threshold ? 0 : std::min(255, (ink - threshold) * 255 / std::max(1, 255 - threshold) + 60);
            if (ink <= threshold)
                a = 0;
            // Coloured lines keep their colour (made lighter); black lines become white.
            int cr = 255, cg = 255, cb = 255;
            if (sat > 60) {
                cr = (r + 255) / 2;
                cg = (g + 255) / 2;
                cb = (b + 255) / 2;
            }
            d[x] = qRgba(cr, cg, cb, a);
        }
    }
    return out;
}

QDoubleSpinBox *spin(QWidget *parent, double lo, double hi, int decimals, double value)
{
    auto *s = new QDoubleSpinBox(parent);
    s->setRange(lo, hi);
    s->setDecimals(decimals);
    s->setValue(value);
    s->setMinimumWidth(110);
    s->setButtonSymbols(QAbstractSpinBox::NoButtons);
    return s;
}
}  // namespace

ResponseTracerDialog::ResponseTracerDialog(const std::vector<dsp::CorrectionPoint> &points, QWidget *parent)
    : QDialog(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(12);

    // ---- Top row: open the data sheet picture, steps ----
    auto *top = new QHBoxLayout;
    top->setSpacing(10);
    openButton_ = new QPushButton(this);
    theme::secondary(openButton_);
    openButton_->setProperty("accent", true);
    top->addWidget(openButton_);
    top->addWidget(new HelpButton(HelpTopic::TraceOpen, this), 0, Qt::AlignVCenter);
    top->addSpacing(16);
    steps_ = new QButtonGroup(this);
    alignStep_ = new QPushButton(this);
    traceStep_ = new QPushButton(this);
    for (QPushButton *b : {alignStep_, traceStep_}) {
        theme::pill(b);
        b->setProperty("tab", true);
        steps_->addButton(b);
        top->addWidget(b);
        top->addWidget(new HelpButton(b == alignStep_ ? HelpTopic::TraceAlign : HelpTopic::TraceDraw, this), 0,
                       Qt::AlignVCenter);
        top->addSpacing(6);
    }
    steps_->setExclusive(true);
    top->addStretch(1);
    layout->addLayout(top);

    guide_ = new QLabel(this);
    guide_->setWordWrap(true);
    layout->addWidget(guide_);

    // ---- Step panels ----
    panels_ = new QStackedWidget(this);
    // Align.
    auto *align = new QWidget(panels_);
    auto *ah = new QHBoxLayout(align);
    ah->setContentsMargins(0, 0, 0, 0);
    ah->setSpacing(10);
    aLabel_ = new QLabel(align);
    bLabel_ = new QLabel(align);
    hzA_ = spin(align, 1, 100000, 1, 20);
    dbA_ = spin(align, -200, 200, 1, -20);
    hzB_ = spin(align, 1, 100000, 1, 20000);
    dbB_ = spin(align, -200, 200, 1, 20);
    hzUnitA_ = new QLabel(QStringLiteral("Hz"), align);
    dbUnitA_ = new QLabel(QStringLiteral("dB"), align);
    hzUnitB_ = new QLabel(QStringLiteral("Hz"), align);
    dbUnitB_ = new QLabel(QStringLiteral("dB"), align);
    alignHelp_ = new HelpButton(HelpTopic::TraceAlign, align);
    ah->addWidget(captionRow(align, aLabel_, new HelpButton(HelpTopic::TraceMarkers, align)));
    ah->addWidget(hzA_);
    ah->addWidget(hzUnitA_);
    ah->addWidget(dbA_);
    ah->addWidget(dbUnitA_);
    ah->addSpacing(18);
    ah->addWidget(bLabel_);
    ah->addWidget(hzB_);
    ah->addWidget(hzUnitB_);
    ah->addWidget(dbB_);
    ah->addWidget(dbUnitB_);
    ah->addWidget(alignHelp_, 0, Qt::AlignVCenter);
    ah->addStretch(1);
    zoomHint_ = new QLabel(align);
    theme::caption(zoomHint_);
    ah->addWidget(zoomHint_);
    ah->addWidget(new HelpButton(HelpTopic::TraceZoom, align), 0, Qt::AlignVCenter);
    panels_->addWidget(align);
    // Trace.
    auto *trace = new QWidget(panels_);
    auto *th = new QHBoxLayout(trace);
    th->setContentsMargins(0, 0, 0, 0);
    th->setSpacing(14);
    autoButton_ = new QPushButton(trace);
    theme::secondary(autoButton_);
    autoButton_->setProperty("accent", true);
    traceHelp_ = new HelpButton(HelpTopic::TraceDraw, trace);
    resolutionLabel_ = new QLabel(trace);
    resolutionCombo_ = new QComboBox(trace);
    rangeLabel_ = new QLabel(trace);
    rangeCombo_ = new QComboBox(trace);
    opacityLabel_ = new QLabel(trace);
    opacity_ = new QSlider(Qt::Horizontal, trace);
    opacity_->setRange(0, 100);
    opacity_->setValue(70);
    opacity_->setFixedWidth(110);
    emphasisLabel_ = new QLabel(trace);
    emphasis_ = new QSlider(Qt::Horizontal, trace);
    emphasis_->setRange(0, 100);
    emphasis_->setValue(40);
    emphasis_->setFixedWidth(110);
    normalizeButton_ = new QPushButton(trace);
    flatButton_ = new QPushButton(trace);
    theme::secondary(normalizeButton_);
    theme::secondary(flatButton_);
    auto *autoRow = new QHBoxLayout;
    autoRow->setSpacing(6);
    autoRow->addWidget(autoButton_);
    autoRow->addWidget(traceHelp_, 0, Qt::AlignVCenter);
    th->addLayout(autoRow);
    struct Field {
        QLabel *label;
        QWidget *control;
        HelpTopic topic;
    };
    for (const Field &f : {Field{resolutionLabel_, resolutionCombo_, HelpTopic::TracePoints},
                           Field{rangeLabel_, rangeCombo_, HelpTopic::TraceRange},
                           Field{opacityLabel_, opacity_, HelpTopic::TraceOpacity},
                           Field{emphasisLabel_, emphasis_, HelpTopic::TraceFaint}}) {
        auto *h = new QHBoxLayout;
        h->setSpacing(8);
        h->addWidget(captionRow(trace, f.label, new HelpButton(f.topic, trace)));
        h->addWidget(f.control);
        th->addLayout(h);
    }
    th->addStretch(1);
    th->addWidget(normalizeButton_);
    th->addWidget(new HelpButton(HelpTopic::TraceNormalize, trace), 0, Qt::AlignVCenter);
    th->addSpacing(6);
    th->addWidget(flatButton_);
    th->addWidget(new HelpButton(HelpTopic::TraceFlat, trace), 0, Qt::AlignVCenter);
    panels_->addWidget(trace);
    panels_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    layout->addWidget(panels_);

    // ---- Editor ----
    editor_ = new ResponseEditor(this);
    editor_->setPoints(points);
    layout->addWidget(editor_, 1);

    // ---- Bottom ----
    auto *bottom = new QHBoxLayout;
    bottom->addStretch(1);
    cancelButton_ = new QPushButton(this);
    okButton_ = new QPushButton(this);
    theme::secondary(cancelButton_);
    theme::secondary(okButton_);
    okButton_->setProperty("accent", true);
    okButton_->setDefault(true);
    bottom->addWidget(cancelButton_);
    bottom->addWidget(okButton_);
    bottom->addWidget(new HelpButton(HelpTopic::TraceUse, this), 0, Qt::AlignVCenter);
    layout->addLayout(bottom);

    connect(openButton_, &QPushButton::clicked, this, &ResponseTracerDialog::openSource);
    connect(alignStep_, &QPushButton::clicked, this, [this] { setStep(0); });
    connect(traceStep_, &QPushButton::clicked, this, [this] { setStep(1); });
    for (QDoubleSpinBox *s : {hzA_, dbA_, hzB_, dbB_})
        connect(s, &QDoubleSpinBox::valueChanged, this, &ResponseTracerDialog::updateMarkerValues);
    connect(autoButton_, &QPushButton::clicked, this, &ResponseTracerDialog::runAutoTrace);
    connect(resolutionCombo_, &QComboBox::currentIndexChanged, this,
            [this] { editor_->setResolution(resolutionCombo_->currentData().toInt()); });
    connect(rangeCombo_, &QComboBox::currentIndexChanged, this,
            [this] { editor_->setDbRange(rangeCombo_->currentData().toDouble()); });
    connect(opacity_, &QSlider::valueChanged, this, [this](int v) { editor_->setImageOpacity(v / 100.0); });
    connect(emphasis_, &QSlider::valueChanged, this, &ResponseTracerDialog::updateImage);
    connect(normalizeButton_, &QPushButton::clicked, editor_, &ResponseEditor::normalizeAt1k);
    connect(flatButton_, &QPushButton::clicked, editor_, &ResponseEditor::flatten);
    connect(cancelButton_, &QPushButton::clicked, this, &QDialog::reject);
    connect(okButton_, &QPushButton::clicked, this, &QDialog::accept);

    retranslateUi();
    resolutionCombo_->setCurrentIndex(1);  // 1/6 octave
    rangeCombo_->setCurrentIndex(1);       // ±20 dB
    editor_->setImageOpacity(0.7);
    setStep(1);
    updateMarkerValues();
    theme::resizeWithinScreen(this, 1180, 780);
    connect(editor_, &ResponseEditor::changed, this, [this] { changed_ = true; });
}

std::vector<dsp::CorrectionPoint> ResponseTracerDialog::points() const
{
    return editor_->points();
}

void ResponseTracerDialog::retranslateUi()
{
    setWindowTitle(tr("Microphone response"));
    openButton_->setText(tr("Open a picture of the data sheet…"));
    alignStep_->setText(tr("1  Line up the graph"));
    traceStep_->setText(tr("2  Trace"));
    aLabel_->setText(tr("A (lower left)"));
    bLabel_->setText(tr("B (upper right)"));
    zoomHint_->setText(tr("Wheel: zoom   Right button: move"));
    autoButton_->setText(tr("Trace automatically"));
    resolutionLabel_->setText(tr("Points"));
    rangeLabel_->setText(tr("Range"));
    opacityLabel_->setText(tr("Picture"));
    emphasisLabel_->setText(tr("Hide faint marks"));
    normalizeButton_->setText(tr("Set 1 kHz to 0 dB"));
    flatButton_->setText(tr("Make flat"));
    cancelButton_->setText(tr("Cancel"));
    okButton_->setText(tr("Use this response"));
    const int r = resolutionCombo_->currentIndex();
    resolutionCombo_->clear();
    for (int n : {3, 6, 12, 24})
        resolutionCombo_->addItem(tr("1/%1 octave").arg(n), n);
    resolutionCombo_->setCurrentIndex(std::max(r, 0));
    const int g = rangeCombo_->currentIndex();
    rangeCombo_->clear();
    for (int v : {10, 20, 30})
        rangeCombo_->addItem(QStringLiteral("±%1 dB").arg(v), v);
    rangeCombo_->setCurrentIndex(std::max(g, 0));
    theme::fitCombo(resolutionCombo_);
    theme::fitCombo(rangeCombo_);
    setStep(steps_->checkedButton() == alignStep_ ? 0 : 1);
}

void ResponseTracerDialog::setStep(int step)
{
    (step == 0 ? alignStep_ : traceStep_)->setChecked(true);
    panels_->setCurrentIndex(step);
    editor_->setMode(step == 0 ? ResponseEditor::Mode::Align : ResponseEditor::Mode::Trace);
    const bool hasImage = editor_->hasImage();
    alignStep_->setEnabled(hasImage);
    autoButton_->setEnabled(hasImage && editor_->alignmentValid());
    opacity_->setEnabled(hasImage);
    emphasis_->setEnabled(hasImage);
    if (step == 0)
        guide_->setText(tr("Drag the pink marker A to the lower left corner of the graph's grid and the teal "
                           "marker B to the upper right corner. Enter the frequency and the dB value printed "
                           "there (often 20 Hz, -20 dB and 20 kHz, +20 dB). The wheel zooms in for exact "
                           "placing. Then go to \"2  Trace\"."));
    else if (hasImage)
        guide_->setText(tr("Check that the picture's grid lies on the grid here (if not, go back to step 1). "
                           "Press \"Trace automatically\", then drag over the curve with the mouse to correct "
                           "it: every point you pass over follows the pointer."));
    else
        guide_->setText(tr("Drag over the graph with the mouse to draw the microphone's response: every point "
                           "you pass over follows the pointer. To trace the graph of a data sheet, open a "
                           "picture of it first (a screenshot of the graph is enough)."));
}

void ResponseTracerDialog::openSource()
{
    QSettings st;
    const QString dir = st.value(QStringLiteral("mics/lastFolder"),
                                 QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                            .toString();
    const QString filter = tr("Pictures (*.png *.jpg *.jpeg *.bmp *.webp)");
    const QString path = QFileDialog::getOpenFileName(this, tr("Open data sheet"), dir, filter);
    if (path.isEmpty())
        return;
    st.setValue(QStringLiteral("mics/lastFolder"), QFileInfo(path).absolutePath());
    path_ = path;
    sourceName_ = QFileInfo(path).fileName();
    loadImage();
}

void ResponseTracerDialog::loadImage()
{
    QImage img(path_);
    if (img.isNull()) {
        QMessageBox::warning(this, windowTitle(), tr("The file could not be opened as a picture."));
        return;
    }
    // Transparent pictures (e.g. screenshots with alpha) are put on white paper.
    QImage paper(img.size(), QImage::Format_RGB32);
    paper.fill(Qt::white);
    QPainter p(&paper);
    p.drawImage(0, 0, img);
    p.end();
    original_ = paper;
    traced_ = true;
    updateImage();
    setStep(0);
}

void ResponseTracerDialog::updateImage()
{
    if (original_.isNull())
        return;
    editor_->setImage(enhance(original_, emphasis_->value()), original_);
}

void ResponseTracerDialog::updateMarkerValues()
{
    editor_->setMarkerValues(hzA_->value(), dbA_->value(), hzB_->value(), dbB_->value());
    autoButton_->setEnabled(editor_->hasImage() && editor_->alignmentValid());
}

void ResponseTracerDialog::runAutoTrace()
{
    const int n = editor_->autoTrace();
    if (n == 0)
        QMessageBox::information(this, windowTitle(),
                                 tr("No line was found. Check the markers in step 1, or trace by hand."));
}

}  // namespace ap::app
