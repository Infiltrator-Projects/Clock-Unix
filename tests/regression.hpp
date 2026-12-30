// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "9223372036854", 13},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "-1", 2},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "-1", 2},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "-1", 2},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "-1", 2},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "-1", 2},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "-1", 2},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "-1", 2},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "-1", 2},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "-1", 2},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "-1", 2},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "-1", 2},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "-1", 2},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "0", 1},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "0", 1},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "0", 1},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "0", 1},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "0", 1},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "0", 1},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "0", 1},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "0", 1},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "0", 1},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "0", 1},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "0", 1},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "0", 1},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "946728000", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "946728000", 9},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "1793102400", 10},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "1793102400", 10},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "-2208943504", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "-2208943504", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "-2208943504", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "-2208943504", 11},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "-2179154204", 11},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "-2179154204", 11},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "-2179154204", 11},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "-1404601750", 11},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "-1404601750", 11},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "-1404601750", 11},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "-761759135", 10},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "-761759135", 10},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "-761759135", 10},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "13348279", 8},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "13348279", 8},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "13348279", 8},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "806048594", 9},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "806048594", 9},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "806048594", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "938781296", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "938781296", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "938781296", 9},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "967811696", 9},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "967811696", 9},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "967811696", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "999002096", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "999002096", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "999002096", 9},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "1264355547", 10},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "1264355547", 10},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "1264355547", 10},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "1711974896", 10},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "1711974896", 10},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "1711974896", 10},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "1743165296", 10},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "1743165296", 10},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "1743165296", 10},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "1772282096", 10},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "1772282096", 10},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "1772282096", 10},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "1833021296", 10},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "1833021296", 10},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "1833021296", 10},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "1880832105", 10},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "1880832105", 10},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "1880832105", 10},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "1880832105", 10},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "2532083696", 10},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "2532083696", 10},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "2532083696", 10},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "2671611918", 10},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "2671611918", 10},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "2671611918", 10},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "3401592725", 10},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "3401592725", 10},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "3401592725", 10},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "4074714011", 10},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "4074714011", 10},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "4074714011", 10},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "4104822896", 10},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "4104822896", 10},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "4104822896", 10},
        {{INT64_MIN, 19800, 65, 20, false, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 19800, 65, 20, true, false}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MIN, 19800, 65, 20, true, true}, nullptr, 512, true, "-9223372036855", 14},
        {{INT64_MAX, 19800, -65, -20, false, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 19800, -65, -20, true, false}, nullptr, 512, true, "9223372036854", 13},
        {{INT64_MAX, 19800, -65, -20, true, true}, nullptr, 512, true, "9223372036854", 13},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, nullptr, 512, true, "-210866803200", 13},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, nullptr, 512, true, "-210866803200", 13},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, nullptr, 512, true, "-210866803200", 13},
        {{-210866760000000001LL, 0, -90, -180, false, false}, nullptr, 512, true, "-210866760001", 13},
        {{-210866760000000001LL, 0, -90, -180, false, true}, nullptr, 512, true, "-210866760001", 13},
        {{-210866760000000001LL, 0, -90, -180, true, true}, nullptr, 512, true, "-210866760001", 13},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, nullptr, 512, true, "-3506760000", 11},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, nullptr, 512, true, "-3506760000", 11},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, nullptr, 512, true, "-3506760000", 11},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "-3506716801", 11},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "-3506716801", 11},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "-3506716801", 11},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 776},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 776},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 225},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 225},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 1},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 1000},
        {{0, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 1000},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 1000},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        if(latitude) reject(p,{0,0,x,0,false,false});
        if(longitude) reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    // Two deterministic sweeps include the Gregorian century exceptions,
    // extreme offsets, both poles and fractionally displaced observations.
    for (int run=0;run<=(extended?1:0);++run) {
        uint64_t state=20261230;
        const int zone[]={0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
        for(int i=0;i<(run?146097:1827);++i) {
            state=state*6364136223846793005ULL+1442695040888963407ULL;
            Time u=(Time(i)+(run?-62091:18628))*day+Time(state%day);
            double y=i%13 ? (int(state%17801)-8900)*0.01 : 90.;
            double z=i%17 ? (int((state>>20)%36001)-18000)*0.01 : -180.;
            for(bool fine:{false,true}) transition(p,{u,zone[i%8],y,z,fine,false});
        }
    }
    for (Time j:{-25567,-1,0,10957,11016,19723,20089,47482})
        for(int d:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for(bool fine:{false,true}) transition(p,{j*day+d,39600,-36.4,145.35,fine,false});

    constexpr I units=86400;
    for(I k=0;k<units;++k) {
        I edge=(day*k+units-1)/units;
        for(int d:{-1,0,1}) transition(p,{edge+d,0,-36.4,145.35,true,false});
    }
    for(I t:{INT64_MIN,INT64_MAX}) for(int z:{INT32_MIN,INT32_MAX})
        transition(p,{t,z,-36.4,145.35,true,false});
    REQUIRE(show(p,{-1,0,0,0,false,false})=="-1" && wait(p,{-1,0,0,0,false,false})==1);
}
