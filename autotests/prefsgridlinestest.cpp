/*
  SPDX-FileCopyrightText: 2026 Margus Laak <margus.laak@redfunction.ee>
  SPDX-License-Identifier: GPL-2.0-or-later WITH LicenseRef-Qt-Commercial-exception-1.0
*/

#include "prefs.h"

#include <QStandardPaths>
#include <QTest>

using namespace EventViews;

namespace
{
class PrefsGridLinesTest : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
    }

    void testDefaults()
    {
        const Prefs prefs;
        // Custom grid lines are opt-in, so the agenda looks unchanged by default.
        QVERIFY(!prefs.agendaGridCustomLines());
        QCOMPARE(prefs.agendaGridHourLineStyle(), Qt::SolidLine);
        QCOMPARE(prefs.agendaGridHalfHourLineStyle(), Qt::DotLine);
        QCOMPARE(prefs.agendaGridDayLineStyle(), Qt::SolidLine);
        // The default line colors are opaque light greys, so a color button shows
        // the color that is actually drawn.
        QCOMPARE(prefs.agendaGridHourLineColor(), QColor(215, 215, 215));
        QCOMPARE(prefs.agendaGridHalfHourLineColor(), QColor(235, 235, 235));
        QCOMPARE(prefs.agendaGridDayLineColor(), QColor(215, 215, 215));
        QCOMPARE(prefs.agendaGridWorkingHoursLineColor(), QColor(215, 198, 130));
    }

    void testStyleRoundTrip_data()
    {
        QTest::addColumn<Qt::PenStyle>("style");
        QTest::newRow("solid") << Qt::SolidLine;
        QTest::newRow("dashed") << Qt::DashLine;
        QTest::newRow("dotted") << Qt::DotLine;
        QTest::newRow("dash-dotted") << Qt::DashDotLine;
        QTest::newRow("hidden") << Qt::NoPen;
    }

    void testStyleRoundTrip()
    {
        QFETCH(const Qt::PenStyle, style);
        Prefs prefs;
        prefs.setAgendaGridHourLineStyle(style);
        prefs.setAgendaGridHalfHourLineStyle(style);
        prefs.setAgendaGridDayLineStyle(style);
        QCOMPARE(prefs.agendaGridHourLineStyle(), style);
        QCOMPARE(prefs.agendaGridHalfHourLineStyle(), style);
        QCOMPARE(prefs.agendaGridDayLineStyle(), style);
    }

    void testUnsupportedStyleFallsBackToSolid()
    {
        Prefs prefs;
        prefs.setAgendaGridHourLineStyle(Qt::DashDotDotLine);
        QCOMPARE(prefs.agendaGridHourLineStyle(), Qt::SolidLine);
    }

    void testColorsKeepAlpha()
    {
        Prefs prefs;
        const QColor color(10, 20, 30, 40);
        prefs.setAgendaGridHourLineColor(color);
        prefs.setAgendaGridHalfHourLineColor(color);
        prefs.setAgendaGridDayLineColor(color);
        prefs.setAgendaGridWorkingHoursLineColor(color);
        QCOMPARE(prefs.agendaGridHourLineColor(), color);
        QCOMPARE(prefs.agendaGridHalfHourLineColor(), color);
        QCOMPARE(prefs.agendaGridDayLineColor(), color);
        QCOMPARE(prefs.agendaGridWorkingHoursLineColor(), color);
    }
};
}

QTEST_MAIN(PrefsGridLinesTest)

#include "prefsgridlinestest.moc"
