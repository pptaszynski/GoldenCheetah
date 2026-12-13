/*
 * Copyright (c) 2008 Sean C. Rhea (srhea@srhea.net)
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation; either version 2 of the License, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc., 51
 * Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "RideMetric.h"
#include "Settings.h"
#include "Zones.h"
#include "HrZones.h"
#include <math.h>
#include "Context.h"
#include "Athlete.h"
#include <QApplication>

class HRBikeScore : public RideMetric {
    Q_DECLARE_TR_FUNCTIONS(HRBikeScore)

    double score;

public:

    HRBikeScore() : score(0.0)
    {
        setSymbol("hr_bike_score");
        setInternalName("hrTSS");
    }
    void initialize() {
        setName(tr("hrTSS"));
        setMetricUnits("");
        setImperialUnits("");
        setType(RideMetric::Total);
    }

    void compute(const RideFile *ride,
                 const Zones *, int,
                 const HrZones *hrZones, int hrZoneRange,
                 const QHash<QString,RideMetric*> &deps,
                 const Context *)
    {
        assert(deps.contains("average_hr"));
        const RideMetric *averageHrMetric = deps.value("average_hr");
        assert(averageHrMetric);
        double hr = averageHrMetric->value(true);

        if (hrZoneRange == -1 || hr == 0) {
            setValue(0);
            return;
        }

        int lt = hrZones->getLT(hrZoneRange);
        assert(lt);
        double timeInFrielZones[10] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
        double tssPerHour[10] = {20, 30, 40, 50, 60, 70, 80, 100, 120, 140};

        foreach(const RideFilePoint *point, ride->dataPoints()) {
            int zone = 0;
            double percentLThr = ((point->hr)/(double) lt)*100.0;
            if (percentLThr >= 65 && percentLThr < 71) {
                zone = 0;
            } else if (percentLThr >= 71 && percentLThr < 76) {
                zone = 1;
            } else if (percentLThr >= 76 && percentLThr < 81) {
                zone = 2;
            } else if (percentLThr >= 81 && percentLThr < 86) {
                zone = 3;
            } else if (percentLThr >= 86 && percentLThr < 90) {
                zone = 4;
            } else if (percentLThr >= 90 && percentLThr < 94) {
                zone = 5;
            } else if (percentLThr >= 94 && percentLThr < 99) {
                zone = 6;
            } else if (percentLThr >= 99 && percentLThr < 102) {
                zone = 7;
            } else if (percentLThr >= 102 && percentLThr < 106) {
                zone = 8;
            } else if (percentLThr >= 106) {
                zone = 9;
            }
            timeInFrielZones[zone] += ride->recIntSecs();
        }

        for (int i = 0; i < 10; i++) {
            score += (timeInFrielZones[i]*tssPerHour[i])/3600;
        }

//        if (hrZones->numZones(hrZoneRange) >0) {
//            assert(deps.contains("time_in_zone_H1"));
//            const RideMetric *time1Metric = deps.value("time_in_zone_H1");
//            assert(time1Metric);
//            double time1 = time1Metric->value(true);
//            double time1hours = time1 / 36000;
//            value += 40 * time1hours;
//        }

//        if (hrZones->numZones(hrZoneRange) >1) {
//            assert(deps.contains("time_in_zone_H2"));
//            const RideMetric *time2Metric = deps.value("time_in_zone_H2");
//            assert(time2Metric);
//            double time2 = time2Metric->value(true);
//            value += 60 * time2/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >2) {
//            assert(deps.contains("time_in_zone_H3"));
//            const RideMetric *time3Metric = deps.value("time_in_zone_H3");
//            assert(time3Metric);
//            double time3 = time3Metric->value(true);
//            value += 70 * time3/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >3) {
//            assert(deps.contains("time_in_zone_H4"));
//            const RideMetric *time4Metric = deps.value("time_in_zone_H4");
//            assert(time4Metric);
//            double time4 = time4Metric->value(true);
//            value += 80 * time4/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >4) {
//            assert(deps.contains("time_in_zone_H5"));
//            const RideMetric *time5Metric = deps.value("time_in_zone_H5");
//            assert(time5Metric);
//            double time5 = time5Metric->value(true);
//            value += 100 * time5/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >5) {
//            assert(deps.contains("time_in_zone_H6"));
//            const RideMetric *time6Metric = deps.value("time_in_zone_H6");
//            assert(time6Metric);
//            double time6 = time6Metric->value(true);
//            value += 120 * time6/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >6) {
//            assert(deps.contains("time_in_zone_H7"));
//            const RideMetric *time7Metric = deps.value("time_in_zone_H7");
//            assert(time7Metric);
//            double time7 = time7Metric->value(true);
//            value += 140 * time7/3600;
//        }

//        if (hrZones->numZones(hrZoneRange) >7) {
//            assert(deps.contains("time_in_zone_H8"));
//            const RideMetric *time8Metric = deps.value("time_in_zone_H8");
//            assert(time8Metric);
//            double time8 = time8Metric->value(true);
//            value += 160 * time8/3600;
//        }

        setValue(score);
        return;
    }
    RideMetric *clone() const { return new HRBikeScore(*this); }
};

static bool added() {
    QVector<QString> deps;
    deps.append("average_hr");
    deps.append("time_in_zone_H1");
    deps.append("time_in_zone_H2");
    deps.append("time_in_zone_H3");
    deps.append("time_in_zone_H4");
    deps.append("time_in_zone_H5");
    deps.append("time_in_zone_H6");
    deps.append("time_in_zone_H7");
    deps.append("time_in_zone_H8");
    RideMetricFactory::instance().addMetric(HRBikeScore(), &deps);
    return true;
}

static bool added_ = added();
