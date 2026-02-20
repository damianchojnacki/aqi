#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

struct AQIBreakpoint {
    double Clow;
    double Chigh;
    int Ilow;
    int Ihigh;
};

static const std::vector<AQIBreakpoint> pm25_bp = {
    {0.0, 12.0, 0, 50},
    {12.1, 35.4, 51, 100},
    {35.5, 55.4, 101, 150},
    {55.5, 150.4, 151, 200},
    {150.5, 250.4, 201, 300},
    {250.5, 350.4, 301, 400},
    {350.5, 500.4, 401, 500}
};

static const std::vector<AQIBreakpoint> pm10_bp = {
    {0, 54, 0, 50},
    {55, 154, 51, 100},
    {155, 254, 101, 150},
    {255, 354, 151, 200},
    {355, 424, 201, 300},
    {425, 504, 301, 400},
    {505, 604, 401, 500}
};

int calcSubIndex(double Cp, const std::vector<AQIBreakpoint>& bp) {
    for (auto &b : bp) {
        if (Cp >= b.Clow && Cp <= b.Chigh) {
            double Ip = ((b.Ihigh - b.Ilow) / (b.Chigh - b.Clow)) *
                        (Cp - b.Clow) + b.Ilow;
            return std::round(Ip);
        }
    }
    return 500;
}

int calculateAQI(double pm25, double pm10) {

    pm25 = floor(pm25 * 10.0) / 10.0;
    pm10 = floor(pm10);

    int aqi_pm25 = calcSubIndex(pm25, pm25_bp);
    int aqi_pm10 = calcSubIndex(pm10, pm10_bp);

    return std::max(aqi_pm25, aqi_pm10);
}
