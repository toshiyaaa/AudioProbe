// SPDX-License-Identifier: GPL-3.0-only
#include "app/Report.h"

#include "dsp/OctaveBands.h"

#include <QApplication>
#include <QBuffer>
#include <QCoreApplication>
#include <QJsonArray>
#include <QFontMetricsF>
#include <QPainter>
#include <QPdfWriter>
#include <QWidget>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {

class Writer {
public:
    Writer(QPdfWriter &pdf, QPainter &p) : pdf_(pdf), p_(p), W(pdf.width()), H(pdf.height())
    {
        bottom_ = H - 16 * px;
    }

    QFontMetricsF font(double pt, bool bold)
    {
        QFont f = QApplication::font();
        f.setPointSizeF(pt);
        f.setBold(bold);
        p_.setFont(f);
        return QFontMetricsF(f, &pdf_);
    }

    void newPage()
    {
        footer();
        pdf_.newPage();
        ++page_;
        y_ = 0;
    }
    void newPageIfUsed()
    {
        if (y_ > 0)
            newPage();
    }
    void need(double h)
    {
        if (y_ + h > bottom_ && y_ > 0)
            newPage();
    }
    void gap(double mm) { y_ += mm * mmPx; }

    void text(const QString &s, double pt, bool bold, double after = 0.25)
    {
        const QFontMetricsF fm = font(pt, bold);
        const QRectF r = p_.boundingRect(QRectF(0, 0, W, H), Qt::TextWordWrap, s);
        need(r.height());
        p_.setPen(ink);
        p_.drawText(QRectF(0, y_, W, r.height()), Qt::TextWordWrap, s);
        y_ += r.height() + fm.height() * after;
    }

    void heading(const QString &s)
    {
        const QFontMetricsF fm = font(13, true);
        need(H * 0.3);  // a section starts with room for its first lines and graph
        p_.fillRect(QRectF(0, y_, W, fm.height() * 1.5), shade);
        p_.setPen(ink);
        p_.drawText(QRectF(3 * mmPx, y_, W, fm.height() * 1.5), Qt::AlignVCenter | Qt::AlignLeft, s);
        y_ += fm.height() * 1.5 + 3 * mmPx;
    }

    void picture(const ReportPicture &pic)
    {
        if (pic.image.isNull())
            return;
        double w = W, h = w * pic.image.height() / std::max(1, pic.image.width());
        const double maxH = H * 0.42;
        if (h > maxH) {
            w *= maxH / h;
            h = maxH;
        }
        const QFontMetricsF fm = font(9.5, true);
        const double titleH = pic.title.isEmpty() ? 0 : fm.height() * 1.3;
        need(titleH + h);
        if (titleH > 0) {
            p_.setPen(ink);
            p_.drawText(QPointF(0, y_ + fm.ascent()), pic.title);
            y_ += titleH;
        }
        p_.drawImage(QRectF(0, y_, w, h), pic.image);
        y_ += h + 4 * mmPx;
    }

    void table(const ReportTable &t)
    {
        if (t.rows.isEmpty())
            return;
        int cols = 0;
        for (const QStringList &r : t.rows)
            cols = std::max(cols, static_cast<int>(r.size()));
        QFontMetricsF fm = font(8, false);
        const double pad = 2 * mmPx;
        double first = 0, minCol = 0;
        for (int r = 0; r < t.rows.size(); ++r) {
            font(8, r == 0);
            fm = QFontMetricsF(p_.font(), &pdf_);
            const QStringList &row = t.rows[r];
            if (!row.isEmpty())
                first = std::max(first, fm.horizontalAdvance(row[0]) + 2 * pad);
            for (int i = 1; i < row.size(); ++i)
                minCol = std::max(minCol, fm.horizontalAdvance(row[i]) + 2 * pad);
        }
        first = std::min(first, W * 0.45);
        const int perBlock = std::max(1, static_cast<int>((W - first) / std::max(minCol, 1.0)));
        const double rowH = fm.height() * 1.45;
        const QFontMetricsF tf = font(10, true);
        for (int from = 1; from < std::max(cols, 2); from += perBlock) {
            const int to = std::min(cols, from + perBlock);
            const double colW = std::min((W - first) / std::max(1, to - from), std::max(minCol, W * 0.09));
            const double tableW = first + colW * (to - from);
            const double titleH = t.title.isEmpty() ? 0 : tf.height() * 1.3;
            // A short block stays on one page; a long one starts with at least a few rows.
            const double blockH = titleH + rowH * t.rows.size();
            need(blockH <= bottom_ ? blockH : titleH + rowH * 6);
            if (titleH > 0) {
                font(10, true);
                p_.setPen(ink);
                p_.drawText(QPointF(0, y_ + tf.ascent()), from == 1 ? t.title : t.title + QStringLiteral(" (…)"));
                y_ += titleH;
            }
            auto drawRow = [&](int r) {
                const QStringList &row = t.rows[r];
                font(8, r == 0);
                if (r == 0)
                    p_.fillRect(QRectF(0, y_, tableW, rowH), shade);
                p_.setPen(ink);
                if (!row.isEmpty())
                    p_.drawText(QRectF(pad, y_, first - pad, rowH), Qt::AlignLeft | Qt::AlignVCenter, row[0]);
                for (int i = from; i < to; ++i)
                    if (i < row.size())
                        p_.drawText(QRectF(first + colW * (i - from), y_, colW - pad, rowH),
                                    Qt::AlignRight | Qt::AlignVCenter, row[i]);
                p_.setPen(QPen(rule, px * 0.5));
                p_.drawLine(QPointF(0, y_ + rowH), QPointF(tableW, y_ + rowH));
                y_ += rowH;
            };
            drawRow(0);
            for (int r = 1; r < t.rows.size(); ++r) {
                if (y_ + rowH > bottom_) {
                    newPage();
                    drawRow(0);  // the heads again on the new page
                }
                drawRow(r);
            }
            y_ += 3 * mmPx;
        }
        for (const QString &n : t.notes)
            text(n, 8, false);
        y_ += 2 * mmPx;
    }

    // The assessment: a shaded box with a title, the findings and a caveat.
    void findings(const QList<Finding> &list)
    {
        if (list.isEmpty())
            return;
        const double pad = 3 * mmPx, indent = 4 * mmPx;
        const QFontMetricsF tf = font(10.5, true);
        need(tf.height() * 4);
        p_.setPen(ink);
        p_.drawText(QPointF(0, y_ + tf.ascent()), AssessmentText::title());
        y_ += tf.height() * 1.3;
        for (const Finding &f : list) {
            const bool heading = f.kind == Finding::Heading;
            const QString s = heading ? f.text : AssessmentText::lines({f}).value(0);
            const QFontMetricsF fm = font(9, heading);
            const QRectF r = p_.boundingRect(QRectF(0, 0, W - indent - pad, H), Qt::TextWordWrap, s);
            need(r.height() + fm.height() * 0.3);
            const double x = heading ? 0 : indent;
            if (!heading) {
                QColor c = f.kind == Finding::Good      ? QColor(0x1a, 0x9e, 0x8c)
                           : f.kind == Finding::Note    ? QColor(0xd9, 0x8a, 0x00)
                           : f.kind == Finding::Problem ? QColor(0xd6, 0x33, 0x48)
                                                        : QColor(0x3a, 0x7b, 0xd5);
                p_.fillRect(QRectF(0, y_ + fm.height() * 0.15, 1.2 * mmPx, r.height() - fm.height() * 0.3), c);
            }
            p_.setPen(ink);
            p_.drawText(QRectF(x, y_, W - x - pad, r.height()), Qt::TextWordWrap, s);
            y_ += r.height() + fm.height() * (heading ? 0.15 : 0.35);
        }
        text(AssessmentText::caveat(), 8, false);
        gap(3);
    }

    void footer()
    {
        const QFontMetricsF fm = font(8, false);
        p_.setPen(ink);
        p_.drawText(QRectF(0, H - fm.height(), W, fm.height()), Qt::AlignRight,
                    QStringLiteral("AudioProbe · %1").arg(page_));
    }

    const double px = 300.0 / 96.0;
    const double mmPx = 300.0 / 25.4;
    const QColor ink{0x20, 0x24, 0x2c}, rule{0xc0, 0xc4, 0xcc}, shade{0xe8, 0xeb, 0xf0};

private:
    QPdfWriter &pdf_;
    QPainter &p_;
    const double W, H;
    double bottom_ = 0;
    double y_ = 0;
    int page_ = 1;
};

}  // namespace

QString reportNumber(double v, int digits)
{
    if (!std::isfinite(v) || v < -1e30)
        return QStringLiteral("—");
    QString s = QString::number(v, 'f', digits);
    if (s.startsWith(QLatin1Char('-')) && s.mid(1).toDouble() == 0.0)
        s.remove(0, 1);
    return s;
}

QImage renderGraph(QWidget *w, QSize size)
{
    // A widget hidden on purpose (e.g. the graph of another view) does not
    // keep a new size: it is shown for the moment of the picture.
    const bool hidden = w->isHidden();
    const QRect old = w->geometry();
    if (hidden)
        w->setVisible(true);
    // Every picture stands alone: its frequency scale is always drawn (on the
    // screen only the lowest graph of a column has it).
    const QVariant labels = w->property("frequencyLabelsVisible");
    const bool force = labels.isValid() && !labels.toBool();
    if (force)
        w->setProperty("frequencyLabelsVisible", true);
    w->resize(size);
    const QImage image = w->grab().toImage();
    if (force)
        w->setProperty("frequencyLabelsVisible", false);
    if (hidden)
        w->setVisible(false);
    w->setGeometry(old);
    return image;
}

bool writeReport(const QString &path, const ReportContent &c, QString *error)
{
    QPdfWriter pdf(path);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);
    pdf.setResolution(300);
    pdf.setTitle(c.title);
    pdf.setCreator(QStringLiteral("AudioProbe"));
    QPainter p(&pdf);
    if (!p.isActive()) {
        if (error)
            *error = path;
        return false;
    }
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    Writer w(pdf, p);
    w.text(c.title, 17, true, 0.4);
    for (const QString &line : c.conditions)
        w.text(line, 9, false, 0.15);
    w.gap(5);
    auto writeSections = [&w](const QList<ReportSection> &sections) {
    for (const ReportSection &s : sections) {
        w.heading(s.title);
        for (const QString &line : s.lines)
            w.text(line, 9, false, 0.15);
        if (!s.lines.isEmpty())
            w.gap(3);
        w.findings(s.findings);
        for (const ReportPicture &pic : s.pictures)
            w.picture(pic);
        for (const ReportTable &t : s.tables)
            w.table(t);
        for (const QString &n : s.notes)
            w.text(n, 8, false);
        w.gap(4);
    }
    };
    writeSections(c.sections);
    // The first part follows the title on the first page; the others start a page.
    bool follows = c.sections.isEmpty();
    for (const ReportPart &part : c.parts) {
        if (!follows)
            w.newPageIfUsed();
        follows = false;
        w.text(part.title, 15, true, 0.4);
        for (const QString &line : part.conditions)
            w.text(line, 9, false, 0.15);
        w.gap(5);
        writeSections(part.sections);
    }
    w.footer();
    p.end();
    return true;
}

// ------------------------------------------------------------- comparing

QList<ReportSection> compareParts(const QList<ReportPart> &parts)
{
    QList<ReportSection> out;
    for (const ReportKind kind : {ReportKind::Spectrum, ReportKind::Transfer})
      for (int condition = 0; condition < 4; ++condition) {
        QList<ReportBands> all;
        QStringList names;
        int places = 0;
        for (const ReportPart &p : parts)
            for (const ReportSection &s : p.sections) {
                if (s.kind != kind)
                    continue;
                bool counted = false;
                for (const ReportBands &b : s.bands) {
                    if (b.condition != condition)
                        continue;
                    if (!counted)
                        ++places;
                    counted = true;
                    all << b;
                    names << (s.bands.size() > 1 ? QStringLiteral("%1 · %2").arg(p.title, b.name) : p.title);
                }
            }
        if (places < 2 || all.size() < 2)
            continue;
        ReportSection r;
        r.kind = kind;
        const bool spectrum = kind == ReportKind::Spectrum;
        static const char *const what[] = {
            QT_TRANSLATE_NOOP("ap::app::Report", "Comparison: spectrum (generator stopped)"),
            QT_TRANSLATE_NOOP("ap::app::Report", "Comparison: spectrum (pink noise)"),
            QT_TRANSLATE_NOOP("ap::app::Report", "Comparison: spectrum (white noise)"),
            QT_TRANSLATE_NOOP("ap::app::Report", "Comparison: spectrum (sine wave)")};
        r.title = spectrum ? QCoreApplication::translate("ap::app::Report", what[condition])
                           : QCoreApplication::translate("ap::app::Report", "Comparison: transfer function");
        std::vector<std::vector<analysis::BandLevel>> mics;
        for (const ReportBands &b : all)
            mics.push_back(b.thirds);
        r.findings << AssessmentText::spread(analysis::assessSpread(mics), static_cast<int>(mics.size()));
        // The levels side by side: one column per place, 1/3 octaves 20 Hz–20 kHz.
        ReportTable t;
        t.title = QCoreApplication::translate("ap::app::Report", "1/3 octave levels by place");
        QStringList head{QCoreApplication::translate("ap::app::Report", "Band (Hz)")};
        for (int i = 0; i < all.size(); ++i)
            head << QString::number(i + 1);
        t.rows << head;
        std::vector<double> centres;
        for (const ReportBands &b : all)
            for (const auto &x : b.thirds)
                if (std::none_of(centres.begin(), centres.end(),
                                 [&](double c) { return std::abs(c / x.hz - 1.0) < 0.03; }))
                    centres.push_back(x.hz);
        std::sort(centres.begin(), centres.end());
        for (double c : centres) {
            QStringList row{QString::fromStdString(dsp::nominalLabel(c))};
            for (const ReportBands &b : all) {
                double v = NAN;
                for (const auto &x : b.thirds)
                    if (std::abs(c / x.hz - 1.0) < 0.03)
                        v = x.db;
                row << reportNumber(v, 1);
            }
            t.rows << row;
        }
        for (int i = 0; i < all.size(); ++i)
            t.notes << QStringLiteral("%1: %2").arg(i + 1).arg(names[i]);
        r.tables << t;
        out << r;
    }
    return out;
}

// ------------------------------------------------------------------ file

namespace {
QJsonArray strings(const QStringList &l)
{
    return QJsonArray::fromStringList(l);
}
QStringList strings(const QJsonValue &v)
{
    QStringList out;
    for (const QJsonValue &x : v.toArray())
        out << x.toString();
    return out;
}
}  // namespace

QJsonObject reportfile::toJson(const ReportPart &part)
{
    QJsonArray sections;
    for (const ReportSection &s : part.sections) {
        QJsonArray findings, pictures, tables, bands;
        for (const Finding &f : s.findings)
            findings.append(QJsonObject{{QStringLiteral("kind"), static_cast<int>(f.kind)},
                                        {QStringLiteral("text"), f.text}});
        for (const ReportPicture &p : s.pictures) {
            QByteArray png;
            QBuffer buf(&png);
            buf.open(QIODevice::WriteOnly);
            p.image.save(&buf, "PNG");
            pictures.append(QJsonObject{{QStringLiteral("title"), p.title},
                                        {QStringLiteral("png"), QString::fromLatin1(png.toBase64())}});
        }
        for (const ReportTable &t : s.tables) {
            QJsonArray rows;
            for (const QStringList &r : t.rows)
                rows.append(strings(r));
            tables.append(QJsonObject{{QStringLiteral("title"), t.title},
                                      {QStringLiteral("rows"), rows},
                                      {QStringLiteral("notes"), strings(t.notes)}});
        }
        for (const ReportBands &b : s.bands) {
            QJsonArray hz, db;
            for (const auto &x : b.thirds) {
                hz.append(x.hz);
                db.append(std::isfinite(x.db) ? QJsonValue(x.db) : QJsonValue());
            }
            bands.append(QJsonObject{{QStringLiteral("name"), b.name},
                                     {QStringLiteral("condition"), b.condition},
                                     {QStringLiteral("hz"), hz},
                                     {QStringLiteral("db"), db}});
        }
        sections.append(QJsonObject{{QStringLiteral("kind"), static_cast<int>(s.kind)},
                                    {QStringLiteral("title"), s.title},
                                    {QStringLiteral("lines"), strings(s.lines)},
                                    {QStringLiteral("findings"), findings},
                                    {QStringLiteral("pictures"), pictures},
                                    {QStringLiteral("tables"), tables},
                                    {QStringLiteral("notes"), strings(s.notes)},
                                    {QStringLiteral("bands"), bands}});
    }
    return QJsonObject{{QStringLiteral("format"), QString::fromLatin1(kFormat)},
                       {QStringLiteral("version"), kVersion},
                       {QStringLiteral("title"), part.title},
                       {QStringLiteral("conditions"), strings(part.conditions)},
                       {QStringLiteral("sections"), sections}};
}

bool reportfile::fromJson(const QJsonObject &o, ReportPart *part, QString *error)
{
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat) ||
        o.value(QStringLiteral("version")).toInt() > kVersion) {
        if (error)
            *error = QCoreApplication::translate("ap::app::Report",
                                                 "The report of the snapshot could not be read (not this format, or "
                                                 "saved by a newer version of AudioProbe).");
        return false;
    }
    ReportPart r;
    r.title = o.value(QStringLiteral("title")).toString();
    r.conditions = strings(o.value(QStringLiteral("conditions")));
    for (const QJsonValue &sv : o.value(QStringLiteral("sections")).toArray()) {
        const QJsonObject so = sv.toObject();
        ReportSection s;
        const int kind = so.value(QStringLiteral("kind")).toInt(-1);
        s.kind = kind >= 0 && kind <= 3 ? static_cast<ReportKind>(kind) : ReportKind::None;
        s.title = so.value(QStringLiteral("title")).toString();
        s.lines = strings(so.value(QStringLiteral("lines")));
        for (const QJsonValue &v : so.value(QStringLiteral("findings")).toArray()) {
            const QJsonObject f = v.toObject();
            const int k = f.value(QStringLiteral("kind")).toInt(Finding::Info);
            s.findings << Finding{k >= Finding::Heading && k <= Finding::Info ? static_cast<Finding::Kind>(k)
                                                                             : Finding::Info,
                                  f.value(QStringLiteral("text")).toString()};
        }
        for (const QJsonValue &v : so.value(QStringLiteral("pictures")).toArray()) {
            const QJsonObject p = v.toObject();
            ReportPicture pic;
            pic.title = p.value(QStringLiteral("title")).toString();
            pic.image.loadFromData(QByteArray::fromBase64(p.value(QStringLiteral("png")).toString().toLatin1()), "PNG");
            s.pictures << pic;
        }
        for (const QJsonValue &v : so.value(QStringLiteral("tables")).toArray()) {
            const QJsonObject t = v.toObject();
            ReportTable tab;
            tab.title = t.value(QStringLiteral("title")).toString();
            for (const QJsonValue &rv : t.value(QStringLiteral("rows")).toArray())
                tab.rows << strings(rv);
            tab.notes = strings(t.value(QStringLiteral("notes")));
            s.tables << tab;
        }
        s.notes = strings(so.value(QStringLiteral("notes")));
        for (const QJsonValue &v : so.value(QStringLiteral("bands")).toArray()) {
            const QJsonObject b = v.toObject();
            ReportBands rb;
            rb.name = b.value(QStringLiteral("name")).toString();
            rb.condition = b.value(QStringLiteral("condition")).toInt();
            const QJsonArray hz = b.value(QStringLiteral("hz")).toArray(), db = b.value(QStringLiteral("db")).toArray();
            for (qsizetype i = 0; i < hz.size() && i < db.size(); ++i)
                rb.thirds.push_back({hz[i].toDouble(), db[i].isDouble() ? db[i].toDouble() : NAN});
            s.bands << rb;
        }
        r.sections << s;
    }
    *part = r;
    return true;
}

}  // namespace ap::app
