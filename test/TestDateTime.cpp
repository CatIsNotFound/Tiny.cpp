/*************************************************************************************
 * MIT License                                                                       *
 *                                                                                   *
 * Copyright (c) 2026 CatIsNotFound                                                  *
 *                                                                                   *
 * Permission is hereby granted, free of charge, to any person obtaining a copy      *
 * of this software and associated documentation files (the "Software"), to deal     *
 * in the Software without restriction, including without limitation the rights      *
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell         *
 * copies of the Software, and to permit persons to whom the Software is             *
 * furnished to do so, subject to the following conditions:                          *
 *                                                                                   *
 * The above copyright notice and this permission notice shall be included in all    *
 * copies or substantial portions of the Software.                                   *
 *                                                                                   *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR        *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,          *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE       *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER            *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,     *
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     *
 * SOFTWARE.                                                                         *
 *                                                                                   *
 *************************************************************************************/

#include "../src/DateTime/DateTime.hpp"
#include <gtest/gtest.h>
#include <cstdint>
using namespace Tiny::DT;

// =============================================================================
// DateTime Enum Tests
// =============================================================================

TEST(MonthEnumTest, Values) {
    EXPECT_EQ(static_cast<int>(Month::January), 1);
    EXPECT_EQ(static_cast<int>(Month::Jan), 1);
    EXPECT_EQ(static_cast<int>(Month::February), 2);
    EXPECT_EQ(static_cast<int>(Month::Feb), 2);
    EXPECT_EQ(static_cast<int>(Month::June), 6);
    EXPECT_EQ(static_cast<int>(Month::Jun), 6);
    EXPECT_EQ(static_cast<int>(Month::July), 7);
    EXPECT_EQ(static_cast<int>(Month::Jul), 7);
    EXPECT_EQ(static_cast<int>(Month::December), 12);
    EXPECT_EQ(static_cast<int>(Month::Dec), 12);
}

TEST(WeekdayEnumTest, Values) {
    EXPECT_EQ(static_cast<int>(Weekday::Sunday), 0);
    EXPECT_EQ(static_cast<int>(Weekday::Sun), 0);
    EXPECT_EQ(static_cast<int>(Weekday::Monday), 1);
    EXPECT_EQ(static_cast<int>(Weekday::Mon), 1);
    EXPECT_EQ(static_cast<int>(Weekday::Saturday), 6);
    EXPECT_EQ(static_cast<int>(Weekday::Sat), 6);
}

// =============================================================================
// DateTime Helper Function Tests
// =============================================================================

TEST(MonthNameTest, FullNames) {
    EXPECT_STREQ(monthName(Month::January), "January");
    EXPECT_STREQ(monthName(Month::February), "February");
    EXPECT_STREQ(monthName(Month::March), "March");
    EXPECT_STREQ(monthName(Month::April), "April");
    EXPECT_STREQ(monthName(Month::May), "May");
    EXPECT_STREQ(monthName(Month::June), "June");
    EXPECT_STREQ(monthName(Month::July), "July");
    EXPECT_STREQ(monthName(Month::August), "August");
    EXPECT_STREQ(monthName(Month::September), "September");
    EXPECT_STREQ(monthName(Month::October), "October");
    EXPECT_STREQ(monthName(Month::November), "November");
    EXPECT_STREQ(monthName(Month::December), "December");
}

TEST(MonthNameTest, ShortNames) {
    EXPECT_STREQ(monthName(Month::January, true), "Jan");
    EXPECT_STREQ(monthName(Month::February, true), "Feb");
    EXPECT_STREQ(monthName(Month::March, true), "Mar");
    EXPECT_STREQ(monthName(Month::April, true), "Apr");
    EXPECT_STREQ(monthName(Month::May, true), "May");
    EXPECT_STREQ(monthName(Month::June, true), "Jun");
    EXPECT_STREQ(monthName(Month::July, true), "Jul");
    EXPECT_STREQ(monthName(Month::August, true), "Aug");
    EXPECT_STREQ(monthName(Month::September, true), "Sep");
    EXPECT_STREQ(monthName(Month::October, true), "Oct");
    EXPECT_STREQ(monthName(Month::November, true), "Nov");
    EXPECT_STREQ(monthName(Month::December, true), "Dec");
}

TEST(WeekDayNameTest, FullNames) {
    EXPECT_STREQ(weekDayName(Weekday::Sunday), "Sunday");
    EXPECT_STREQ(weekDayName(Weekday::Monday), "Monday");
    EXPECT_STREQ(weekDayName(Weekday::Tuesday), "Tuesday");
    EXPECT_STREQ(weekDayName(Weekday::Wednesday), "Wednesday");
    EXPECT_STREQ(weekDayName(Weekday::Thursday), "Thursday");
    EXPECT_STREQ(weekDayName(Weekday::Friday), "Friday");
    EXPECT_STREQ(weekDayName(Weekday::Saturday), "Saturday");
}

TEST(WeekDayNameTest, ShortNames) {
    EXPECT_STREQ(weekDayName(Weekday::Sunday, true), "Sun");
    EXPECT_STREQ(weekDayName(Weekday::Monday, true), "Mon");
    EXPECT_STREQ(weekDayName(Weekday::Tuesday, true), "Tue");
    EXPECT_STREQ(weekDayName(Weekday::Wednesday, true), "Wed");
    EXPECT_STREQ(weekDayName(Weekday::Thursday, true), "Thur");
    EXPECT_STREQ(weekDayName(Weekday::Friday, true), "Fri");
    EXPECT_STREQ(weekDayName(Weekday::Saturday, true), "Sat");
}

// =============================================================================
// DateTime Constructor Tests
// =============================================================================

TEST(DateTimeConstructorTest, FromComponents) {
    DateTime dt(2026, 6, 29, 12, 30, 45, 500, 1);
    EXPECT_TRUE(dt.isValid());
    EXPECT_EQ(dt.year(), 2026);
    EXPECT_EQ(dt.month(), 6);
    EXPECT_EQ(dt.day(), 29);
    EXPECT_EQ(dt.hour(), 12);
    EXPECT_EQ(dt.minute(), 30);
    EXPECT_EQ(dt.second(), 45);
    EXPECT_EQ(dt.millisecond(), 500);
    EXPECT_EQ(dt.weekday(), 1);
}

TEST(DateTimeConstructorTest, DefaultMillisAndWeekday) {
    DateTime dt(2026, 1, 1, 0, 0, 0);
    EXPECT_TRUE(dt.isValid());
    EXPECT_EQ(dt.millisecond(), 0);
    EXPECT_EQ(dt.weekday(), 4);
    EXPECT_TRUE(dt.isLocalTime());
}

TEST(DateTimeConstructorTest, FromTimestamp) {
    DateTime dt(0);
    EXPECT_TRUE(dt.isValid());
    EXPECT_TRUE(dt.isLocalTime());
}

TEST(DateTimeConstructorTest, EpochTimestamp) {
    DateTime dt(1000);
    EXPECT_TRUE(dt.isValid());
    EXPECT_TRUE(dt.isLocalTime());
}

TEST(DateTimeConstructorTest, ExplicitUtcTime) {
    DateTime dt(2026, 6, 29, 12, 30, 45, 500, 1, false);
    EXPECT_TRUE(dt.isValid());
    EXPECT_FALSE(dt.isLocalTime());
}

TEST(DateTimeConstructorTest, TimestampWithUtcFlag) {
    DateTime dt(0, false);
    EXPECT_TRUE(dt.isValid());
    EXPECT_FALSE(dt.isLocalTime());
}

// =============================================================================
// DateTime Getter Tests
// =============================================================================

TEST(DateTimeGetterTest, AllGetters) {
    DateTime dt(2026, 6, 29, 14, 30, 45, 123, 1);
    EXPECT_EQ(dt.year(), 2026);
    EXPECT_EQ(dt.month(), 6);
    EXPECT_EQ(dt.day(), 29);
    EXPECT_EQ(dt.hour(), 14);
    EXPECT_EQ(dt.minute(), 30);
    EXPECT_EQ(dt.second(), 45);
    EXPECT_EQ(dt.millisecond(), 123);
    EXPECT_EQ(dt.weekday(), 1);
    EXPECT_TRUE(dt.isLocalTime());
}

TEST(DateTimeGetterTest, TimestampsPositive) {
    DateTime dt(2026, 6, 29, 12, 0, 0);
    EXPECT_GT(dt.timestamps(), 0);
}

TEST(DateTimeGetterTest, LocalVsUtcComponents) {
    DateTime dt_local(2026, 6, 29, 12, 0, 0, 0, 1, true);
    DateTime dt_utc(2026, 6, 29, 12, 0, 0, 0, 1, false);

    EXPECT_TRUE(dt_local.isLocalTime());
    EXPECT_FALSE(dt_utc.isLocalTime());

    EXPECT_NE(dt_local.timestamps(), dt_utc.timestamps());
}

TEST(DateTimeGetterTest, NegativeTimestamp) {
    DateTime dt(-86400000LL, false);
    EXPECT_TRUE(dt.isValid());
    EXPECT_EQ(dt.year(), 1969);
    EXPECT_EQ(dt.month(), 12);
    EXPECT_EQ(dt.day(), 31);
}

// =============================================================================
// DateTime Comparison Operator Tests
// =============================================================================

TEST(DateTimeComparisonTest, Equality) {
    DateTime dt1(2026, 6, 29, 12, 0, 0);
    DateTime dt2(2026, 6, 29, 12, 0, 0);
    DateTime dt3(2026, 6, 29, 13, 0, 0);

    EXPECT_TRUE(dt1 == dt2);
    EXPECT_FALSE(dt1 == dt3);
    EXPECT_FALSE(dt1 != dt2);
    EXPECT_TRUE(dt1 != dt3);
}

TEST(DateTimeComparisonTest, LessThan) {
    DateTime dt1(2026, 6, 29, 12, 0, 0);
    DateTime dt2(2026, 6, 29, 13, 0, 0);

    EXPECT_TRUE(dt1 < dt2);
    EXPECT_FALSE(dt2 < dt1);
    EXPECT_FALSE(dt1 < dt1);
}

TEST(DateTimeComparisonTest, LessThanOrEqual) {
    DateTime dt1(2026, 6, 29, 12, 0, 0);
    DateTime dt2(2026, 6, 29, 13, 0, 0);

    EXPECT_TRUE(dt1 <= dt2);
    EXPECT_TRUE(dt1 <= dt1);
    EXPECT_FALSE(dt2 <= dt1);
}

TEST(DateTimeComparisonTest, GreaterThan) {
    DateTime dt1(2026, 6, 29, 12, 0, 0);
    DateTime dt2(2026, 6, 29, 13, 0, 0);

    EXPECT_TRUE(dt2 > dt1);
    EXPECT_FALSE(dt1 > dt2);
    EXPECT_FALSE(dt1 > dt1);
}

TEST(DateTimeComparisonTest, GreaterThanOrEqual) {
    DateTime dt1(2026, 6, 29, 12, 0, 0);
    DateTime dt2(2026, 6, 29, 13, 0, 0);

    EXPECT_TRUE(dt2 >= dt1);
    EXPECT_TRUE(dt1 >= dt1);
    EXPECT_FALSE(dt1 >= dt2);
}

TEST(DateTimeComparisonTest, LocalVsUtcEquality) {
    DateTime dt_local(2026, 6, 29, 12, 0, 0, 0, 1, true);
    DateTime dt_utc(2026, 6, 29, 12, 0, 0, 0, 1, false);

    EXPECT_FALSE(dt_local == dt_utc);
    EXPECT_TRUE(dt_local != dt_utc);
}

TEST(DateTimeComparisonTest, SameTimestampDifferentTimezone) {
    DateTime dt1(0, true);
    DateTime dt2(0, false);

    EXPECT_EQ(dt1.timestamps(), dt2.timestamps());
    EXPECT_FALSE(dt1 == dt2);
}

// =============================================================================
// DateTime Arithmetic Operator Tests (with Duration)
// =============================================================================

TEST(DateTimeArithmeticTest, AddDurationLocal) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    DateTime result = dt + 3600000LL;
    EXPECT_EQ(result.timestamps() - original_ts, 3600000LL);
    EXPECT_EQ(dt.timestamps(), original_ts);
}

TEST(DateTimeArithmeticTest, AddDurationUtc) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, false);

    DateTime result = dt + 3600000LL;
    EXPECT_EQ(result.timestamps(), 3600000LL);
    EXPECT_EQ(dt.timestamps(), 0LL);
}

TEST(DateTimeArithmeticTest, SubtractDurationLocal) {
    DateTime dt(1970, 1, 1, 2, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    DateTime result = dt - 3600000LL;
    EXPECT_EQ(result.timestamps() - (original_ts - 3600000LL), 0);
}

TEST(DateTimeArithmeticTest, SubtractDurationUtc) {
    DateTime dt(1970, 1, 1, 2, 0, 0, 0, 0, false);

    DateTime result = dt - 3600000LL;
    EXPECT_EQ(result.timestamps(), 3600000LL);
}

TEST(DateTimeArithmeticTest, SubtractDurationUnderflowLocal) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    DateTime result = dt - 3600000LL;
    EXPECT_EQ(dt.timestamps(), original_ts);
    EXPECT_EQ(result.timestamps(), original_ts - 3600000LL);
}

TEST(DateTimeArithmeticTest, SubtractDurationUnderflowUtc) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, false);
    Duration original_ts = dt.timestamps();

    DateTime result = dt - 3600000LL;
    EXPECT_EQ(dt.timestamps(), original_ts);
    EXPECT_EQ(result.timestamps(), original_ts - 3600000LL);
}

TEST(DateTimeArithmeticTest, AddAssignDurationLocal) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    dt += 3600000LL;
    EXPECT_EQ(dt.timestamps() - original_ts, 3600000LL);
}

TEST(DateTimeArithmeticTest, AddAssignDurationUtc) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, false);

    dt += 3600000LL;
    EXPECT_EQ(dt.timestamps(), 3600000LL);
}

TEST(DateTimeArithmeticTest, SubtractAssignDurationLocal) {
    DateTime dt(1970, 1, 1, 2, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    dt -= 3600000LL;
    EXPECT_EQ(dt.timestamps() - (original_ts - 3600000LL), 0);
}

TEST(DateTimeArithmeticTest, SubtractAssignDurationUtc) {
    DateTime dt(1970, 1, 1, 2, 0, 0, 0, 0, false);

    dt -= 3600000LL;
    EXPECT_EQ(dt.timestamps(), 3600000LL);
}

TEST(DateTimeArithmeticTest, SubtractAssignDurationUnderflowLocal) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, true);
    Duration original_ts = dt.timestamps();

    dt -= 3600000LL;
    EXPECT_EQ(dt.timestamps(), original_ts - 3600000LL);
}

TEST(DateTimeArithmeticTest, SubtractAssignDurationUnderflowUtc) {
    DateTime dt(1970, 1, 1, 0, 0, 0, 0, 0, false);

    dt -= 3600000LL;
    EXPECT_EQ(dt.timestamps(), -3600000LL);
}

TEST(DateTimeArithmeticTest, DurationBetweenLocalDateTimes) {
    DateTime dt1(1970, 1, 1, 8, 0, 0, 0, 0, true);
    DateTime dt2(1970, 1, 1, 7, 0, 0, 0, 0, true);

    Duration diff = dt1 - dt2;
    EXPECT_EQ(diff, 3600000LL);
}

TEST(DateTimeArithmeticTest, DurationBetweenUtcDateTimes) {
    DateTime dt1(1970, 1, 1, 8, 0, 0, 0, 0, false);
    DateTime dt2(1970, 1, 1, 7, 0, 0, 0, 0, false);

    Duration diff = dt1 - dt2;
    EXPECT_EQ(diff, 3600000LL);
}

TEST(DateTimeArithmeticTest, DurationBetweenDateTimesNegative) {
    DateTime dt1(1970, 1, 1, 7, 0, 0, 0, 0, true);
    DateTime dt2(1970, 1, 1, 8, 0, 0, 0, 0, true);

    Duration diff = dt1 - dt2;
    EXPECT_EQ(diff, -3600000LL);
}

TEST(DateTimeArithmeticTest, DurationBetweenDifferentTimezones) {
    DateTime dt_local(1970, 1, 1, 0, 0, 0, 0, 0, true);
    DateTime dt_utc(1970, 1, 1, 0, 0, 0, 0, 0, false);

    Duration diff = dt_local - dt_utc;
    EXPECT_NE(diff, 0);
    EXPECT_LT(std::abs(diff), 24 * 3600000LL);
}

TEST(DateTimeArithmeticTest, AddPreservesTimezone) {
    DateTime dt_utc(1970, 1, 1, 0, 0, 0, 0, 0, false);
    DateTime dt_local(1970, 1, 1, 0, 0, 0, 0, 0, true);

    DateTime result_utc = dt_utc + 3600000LL;
    DateTime result_local = dt_local + 3600000LL;

    EXPECT_FALSE(result_utc.isLocalTime());
    EXPECT_TRUE(result_local.isLocalTime());
}

TEST(DateTimeArithmeticTest, SubtractPreservesTimezone) {
    DateTime dt_utc(1970, 1, 1, 2, 0, 0, 0, 0, false);
    DateTime dt_local(1970, 1, 1, 2, 0, 0, 0, 0, true);

    DateTime result_utc = dt_utc - 3600000LL;
    DateTime result_local = dt_local - 3600000LL;

    EXPECT_FALSE(result_utc.isLocalTime());
    EXPECT_TRUE(result_local.isLocalTime());
}

TEST(DateTimeArithmeticTest, AddAssignPreservesTimezone) {
    DateTime dt_utc(1970, 1, 1, 0, 0, 0, 0, 0, false);
    DateTime dt_local(1970, 1, 1, 0, 0, 0, 0, 0, true);

    dt_utc += 3600000LL;
    dt_local += 3600000LL;

    EXPECT_FALSE(dt_utc.isLocalTime());
    EXPECT_TRUE(dt_local.isLocalTime());
}

TEST(DateTimeArithmeticTest, SubtractAssignPreservesTimezone) {
    DateTime dt_utc(1970, 1, 1, 2, 0, 0, 0, 0, false);
    DateTime dt_local(1970, 1, 1, 2, 0, 0, 0, 0, true);

    dt_utc -= 3600000LL;
    dt_local -= 3600000LL;

    EXPECT_FALSE(dt_utc.isLocalTime());
    EXPECT_TRUE(dt_local.isLocalTime());
}

TEST(DateTimeArithmeticTest, UtcLocalArithmeticResultsDiffer) {
    DateTime dt_utc(1970, 1, 1, 0, 0, 0, 0, 0, false);
    DateTime dt_local(1970, 1, 1, 0, 0, 0, 0, 0, true);

    DateTime result_utc = dt_utc + 86400000LL;
    DateTime result_local = dt_local + 86400000LL;

    EXPECT_EQ(result_utc.day(), 2);
    EXPECT_EQ(result_local.day(), 2);

    EXPECT_NE(result_utc.timestamps(), result_local.timestamps());
}

// =============================================================================
// DateTime Reset Method Tests
// =============================================================================

TEST(DateTimeResetTest, ResetWithTimestamp) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(0);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.timestamps(), 0);
}

TEST(DateTimeResetTest, ResetWithNegativeTimestamp) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(-86400000LL, false);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.timestamps(), -86400000LL);
    EXPECT_FALSE(dt.isLocalTime());
    EXPECT_EQ(dt.year(), 1969);
    EXPECT_EQ(dt.month(), 12);
    EXPECT_EQ(dt.day(), 31);
}

TEST(DateTimeResetTest, ResetWithComponents) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(2025, 1, 1, 0, 0, 0);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.year(), 2025);
    EXPECT_EQ(dt.month(), 1);
    EXPECT_EQ(dt.day(), 1);
}

TEST(DateTimeResetTest, ResetWithComponentsAndWeekday) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(2025, 1, 1, 0, 0, 0, 0, 3);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.year(), 2025);
    EXPECT_EQ(dt.month(), 1);
    EXPECT_EQ(dt.day(), 1);
    EXPECT_EQ(dt.weekday(), 3);
}

TEST(DateTimeResetTest, ResetWithTimestampUtc) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(0, false);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.timestamps(), 0);
    EXPECT_FALSE(dt.isLocalTime());
}

TEST(DateTimeResetTest, ResetWithComponentsUtc) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    bool result = dt.reset(2025, 1, 1, 0, 0, 0, 0, 0, false);
    EXPECT_TRUE(result);
    EXPECT_EQ(dt.year(), 2025);
    EXPECT_FALSE(dt.isLocalTime());
}

// =============================================================================
// DateTime Static Method Tests
// =============================================================================

TEST(DateTimeStaticTest, NowLocalTime) {
    DateTime local_now = DateTime::now(true);

    EXPECT_TRUE(local_now.isValid());
    EXPECT_GT(local_now.year(), 2020);
    EXPECT_TRUE(local_now.isLocalTime());
}

TEST(DateTimeStaticTest, NowUtcTime) {
    DateTime utc_now = DateTime::now(false);

    EXPECT_TRUE(utc_now.isValid());
    EXPECT_GT(utc_now.year(), 2020);
    EXPECT_FALSE(utc_now.isLocalTime());
}

TEST(DateTimeFormatTest, DateFormats) {
    DateTime dt(2026, 6, 29, 14, 30, 45, 123);

    EXPECT_EQ(DateTime::formatString("yyyy-MM-dd", dt), "2026-06-29");
    EXPECT_EQ(DateTime::formatString("yy-MM-dd", dt), "26-06-29");
    EXPECT_EQ(DateTime::formatString("yyyy/MM/dd", dt), "2026/06/29");
    EXPECT_EQ(DateTime::formatString("yyyy.MM.dd", dt), "2026.06.29");
}

TEST(DateTimeFormatTest, TimeFormats) {
    DateTime dt(2026, 6, 29, 14, 30, 45, 123);

    EXPECT_EQ(DateTime::formatString("HH:mm:ss", dt), "14:30:45");
    EXPECT_EQ(DateTime::formatString("HH-mm-ss", dt), "14-30-45");
}

TEST(DateTimeFormatTest, MonthNameFormats) {
    DateTime dt(2026, 6, 29, 12, 0, 0);

    EXPECT_EQ(DateTime::formatString("MMM dd, yyyy", dt), "Jun 29, 2026");
    EXPECT_EQ(DateTime::formatString("MMMM dd, yyyy", dt), "June 29, 2026");
}

TEST(DateTimeFormatTest, MillisecondFormat) {
    DateTime dt(2026, 6, 29, 12, 0, 0, 123);

    EXPECT_EQ(DateTime::formatString("S", dt), "123");
    EXPECT_EQ(DateTime::formatString("SS", dt), "123");
    EXPECT_EQ(DateTime::formatString("SSS", dt), "123");
}

TEST(DateTimeFormatTest, WeekdayFormats) {
    DateTime dt(2026, 6, 29, 12, 0, 0, 0, 1);

    EXPECT_EQ(DateTime::formatString("cc", dt), "01");
    EXPECT_EQ(DateTime::formatString("ccc", dt), "Mon");
    EXPECT_EQ(DateTime::formatString("cccc", dt), "Monday");
}

TEST(DateTimeFormatTest, InstanceMethod) {
    DateTime dt(2026, 6, 29, 14, 30, 45, 123);
    EXPECT_EQ(dt.formatString("yyyy-MM-dd"), "2026-06-29");
    EXPECT_EQ(dt.formatString("HH:mm:ss"), "14:30:45");
}

TEST(DateTimeFormatTest, Hour12Format) {
    DateTime dt1(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("hh:mm:ss", dt1), "02:30:45");

    DateTime dt2(2026, 6, 29, 0, 30, 45);
    EXPECT_EQ(DateTime::formatString("hh:mm:ss", dt2), "12:30:45");

    DateTime dt3(2026, 6, 29, 12, 0, 0);
    EXPECT_EQ(DateTime::formatString("h", dt3), "12");
}

TEST(DateTimeFormatTest, AmPmFormat) {
    DateTime dt_am(2026, 6, 29, 9, 0, 0);
    EXPECT_EQ(DateTime::formatString("a", dt_am), "AM");

    DateTime dt_pm(2026, 6, 29, 14, 0, 0);
    EXPECT_EQ(DateTime::formatString("a", dt_pm), "PM");
}

TEST(DateTimeFormatTest, SingleDigitFormats) {
    DateTime dt(2026, 1, 2, 3, 4, 5);
    EXPECT_EQ(DateTime::formatString("M", dt), "1");
    EXPECT_EQ(DateTime::formatString("d", dt), "2");
    EXPECT_EQ(DateTime::formatString("H", dt), "3");
    EXPECT_EQ(DateTime::formatString("m", dt), "4");
    EXPECT_EQ(DateTime::formatString("s", dt), "5");
}

TEST(DateTimeFormatTest, EscapeCharacter) {
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("\\y\\M\\d", dt), "yMd");
}

// ============================================================================
// formatString edge-case validation tests
// ============================================================================

TEST(DateTimeFormatTest, EscapeTrailingBackslash) {
    // Lone trailing backslash is output literally, then the loop breaks.
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("yy\\", dt), "26\\");
}

TEST(DateTimeFormatTest, EscapeDoubleBackslash) {
    // \\ produces a single literal backslash in the output.
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("\\y\\y", dt), "yy");
    EXPECT_EQ(DateTime::formatString("\\\\y", dt), "\\2026");
}

TEST(DateTimeFormatTest, EscapeNonFormatChar) {
    // Escaping a non-special character just outputs the character.
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("\\X", dt), "X");
    EXPECT_EQ(DateTime::formatString("\\1\\2\\3", dt), "123");
}

TEST(DateTimeFormatTest, EscapeMixedWithFormats) {
    // "Date" contains format chars 'a' (AM/PM) and 'H' is also a format char —
    // so when we want literal "Date" we must escape the format characters.
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("\\D\\a\\t\\e\\: yyyy-MM-dd", dt), "Date: 2026-06-29");
    EXPECT_EQ(DateTime::formatString("\\T\\i\\m\\e\\: HH:mm:ss", dt), "Time: 14:30:45");
}

TEST(DateTimeFormatTest, PureLiteralFormat) {
    // Pick a literal string with NONE of the format specifier characters
    // (y, M, d, H, h, m, s, a, c, S) so every byte passes through unchanged.
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("befg", dt), "befg");
    EXPECT_EQ(DateTime::formatString("---===---", dt), "---===---");
    EXPECT_EQ(DateTime::formatString("...", dt), "...");
}

TEST(DateTimeFormatTest, EmptyFormat) {
    DateTime dt(2026, 6, 29, 14, 30, 45);
    EXPECT_EQ(DateTime::formatString("", dt), "");
}

TEST(DateTimeFormatTest, AllShorthandSpecifiers) {
    // Single-character format specifiers produce unpadded values.
    DateTime dt(2026, 1, 2, 3, 4, 5);
    EXPECT_EQ(DateTime::formatString("y M d H h m s", dt), "2026 1 2 3 3 4 5");
}

TEST(DateTimeFormatTest, WeekdayWithWeekdayInfo) {
    DateTime dt(2026, 6, 29, 12, 0, 0, 0, 1);  // Monday
    EXPECT_EQ(DateTime::formatString("c", dt), "1");
    EXPECT_EQ(DateTime::formatString("cc", dt), "01");
    EXPECT_EQ(DateTime::formatString("ccc", dt), "Mon");
    EXPECT_EQ(DateTime::formatString("cccc", dt), "Monday");
}

TEST(DateTimeFormatTest, NoRepeatedSingleDigitReformat) {
    // 2-digit specifiers pad with zeros, single-digit does not.
    DateTime dt(2026, 1, 2, 3, 4, 5);
    EXPECT_EQ(DateTime::formatString("yyyy-MM-dd HH:mm:ss", dt), "2026-01-02 03:04:05");
    EXPECT_EQ(DateTime::formatString("y-M-d H:m:s", dt), "2026-1-2 3:4:5");
}

TEST(FormatTimeTest, EscapeEdgeCases) {
    // formatTime skips the backslash itself and outputs the next char literally.
    EXPECT_EQ(formatTime("\\d\\H\\m\\s", 3661000), "dHms");
    // dd (day=00) then : then two \ (each skipped) then HH (hour=01)
    EXPECT_EQ(formatTime("dd:\\\\HH", 3661000), "00:\\01");
    // trailing backslash is silently consumed (no next char to output)
    EXPECT_EQ(formatTime("trailing\\", 0), "trailing");
}

TEST(FormatStdTimeTest, Midnight) {
    EXPECT_EQ(formatStdTime(0), "0:00:00");
    EXPECT_EQ(formatStdTime(0, true), "0:00:00.000");
}

TEST(FormatStdTimeTest, MaxButOneDay) {
    EXPECT_EQ(formatStdTime(86399999), "23:59:59");
    EXPECT_EQ(formatStdTime(86399999, true), "23:59:59.999");
}

// =============================================================================
// Time Unit Literal Tests
// =============================================================================

TEST(TimeLiteralTest, Milliseconds) {
    EXPECT_EQ(100_ms, 100LL);
    EXPECT_EQ(0_ms, 0LL);
    EXPECT_EQ(1000_ms, 1000LL);
}

TEST(TimeLiteralTest, Seconds) {
    EXPECT_EQ(1_s, 1000LL);
    EXPECT_EQ(60_s, 60000LL);
    EXPECT_EQ(0_s, 0LL);
}

TEST(TimeLiteralTest, Minutes) {
    EXPECT_EQ(1_m, 60000LL);
    EXPECT_EQ(5_m, 300000LL);
    EXPECT_EQ(0_m, 0LL);
}

TEST(TimeLiteralTest, Hours) {
    EXPECT_EQ(1_h, 3600000LL);
    EXPECT_EQ(24_h, 86400000LL);
    EXPECT_EQ(0_h, 0LL);
}

TEST(TimeLiteralTest, Days) {
    EXPECT_EQ(1_d, 86400000LL);
    EXPECT_EQ(7_d, 604800000LL);
    EXPECT_EQ(0_d, 0LL);
}

TEST(TimeLiteralTest, Weeks) {
    EXPECT_EQ(1_w, 604800000LL);
    EXPECT_EQ(2_w, 1209600000LL);
    EXPECT_EQ(0_w, 0LL);
}

// =============================================================================
// Time Conversion Function Tests
// =============================================================================

TEST(TimeConversionTest, Weeks) {
    EXPECT_EQ(weeks(604800000LL), 1LL);
    EXPECT_EQ(weeks(1209600000LL), 2LL);
    EXPECT_EQ(weeks(1000LL), 0LL);
}

TEST(TimeConversionTest, Days) {
    EXPECT_EQ(days(86400000LL), 1LL);
    EXPECT_EQ(days(172800000LL), 2LL);
    EXPECT_EQ(days(1000LL), 0LL);
}

TEST(TimeConversionTest, Hours) {
    EXPECT_EQ(hours(3600000LL), 1LL);
    EXPECT_EQ(hours(7200000LL), 2LL);
    EXPECT_EQ(hours(1000LL), 0LL);
}

TEST(TimeConversionTest, Minutes) {
    EXPECT_EQ(minutes(60000LL), 1LL);
    EXPECT_EQ(minutes(120000LL), 2LL);
    EXPECT_EQ(minutes(1000LL), 0LL);
}

TEST(TimeConversionTest, Seconds) {
    EXPECT_EQ(seconds(1000LL), 1LL);
    EXPECT_EQ(seconds(2000LL), 2LL);
    EXPECT_EQ(seconds(500LL), 0LL);
}

TEST(TimeConversionTest, Milliseconds) {
    EXPECT_EQ(milliseconds(1000LL), 1000LL);
    EXPECT_EQ(milliseconds(0LL), 0LL);
}

// =============================================================================
// currentTimestamps Tests
// =============================================================================

TEST(CurrentTimestampsTest, ReturnsPositive) {
    Duration ts = currentTimestamps();
    EXPECT_GT(ts, 0LL);
}

TEST(CurrentTimestampsTest, MonotonicallyIncreasing) {
    Duration ts1 = currentTimestamps();
    Duration ts2 = currentTimestamps();
    EXPECT_GE(ts2, ts1);
}

// =============================================================================
// Integration Tests
// =============================================================================

TEST(DateTimeIntegrationTest, LiteralsWithArithmetic) {
    DateTime dt(1970, 1, 1, 0, 0, 0);

    dt += 1_h;
    EXPECT_EQ(dt.hour(), 1);

    dt += 30_m;
    EXPECT_EQ(dt.minute(), 30);

    dt += 45_s;
    EXPECT_EQ(dt.second(), 45);
}

TEST(DateTimeIntegrationTest, TimestampRoundTrip) {
    DateTime dt1(2026, 6, 29, 12, 30, 45, 500);
    Duration ts = dt1.timestamps();

    DateTime dt2(ts);
    EXPECT_TRUE(dt2.isValid());
    EXPECT_EQ(dt1.year(), dt2.year());
    EXPECT_EQ(dt1.month(), dt2.month());
    EXPECT_EQ(dt1.day(), dt2.day());
}

TEST(DateTimeIntegrationTest, FullDateTimeOperations) {
    DateTime dt(1970, 1, 1, 0, 0, 0);

    dt += 1_d;
    EXPECT_EQ(dt.day(), 2);

    dt += 24_h;
    EXPECT_EQ(dt.day(), 3);

    dt -= 1_d;
    EXPECT_EQ(dt.day(), 2);
}

TEST(DateTimeIntegrationTest, LocalTimeRoundTrip) {
    DateTime dt1(2026, 6, 29, 12, 30, 45, 500, 1, true);
    Duration ts = dt1.timestamps();

    DateTime dt2(ts, true);
    EXPECT_TRUE(dt2.isValid());
    EXPECT_TRUE(dt2.isLocalTime());
    EXPECT_EQ(dt1.year(), dt2.year());
    EXPECT_EQ(dt1.month(), dt2.month());
    EXPECT_EQ(dt1.day(), dt2.day());
    EXPECT_EQ(dt1.hour(), dt2.hour());
    EXPECT_EQ(dt1.minute(), dt2.minute());
    EXPECT_EQ(dt1.second(), dt2.second());
}

TEST(DateTimeIntegrationTest, UtcTimeRoundTrip) {
    DateTime dt1(2026, 6, 29, 12, 30, 45, 500, 1, false);
    Duration ts = dt1.timestamps();

    DateTime dt2(ts, false);
    EXPECT_TRUE(dt2.isValid());
    EXPECT_FALSE(dt2.isLocalTime());
    EXPECT_EQ(dt1.year(), dt2.year());
    EXPECT_EQ(dt1.month(), dt2.month());
    EXPECT_EQ(dt1.day(), dt2.day());
    EXPECT_EQ(dt1.hour(), dt2.hour());
    EXPECT_EQ(dt1.minute(), dt2.minute());
    EXPECT_EQ(dt1.second(), dt2.second());
}

TEST(DateTimeIntegrationTest, NegativeTimestampRoundTrip) {
    DateTime dt1(1969, 12, 31, 0, 0, 0, 0, 0, false);
    Duration ts = dt1.timestamps();

    DateTime dt2(ts, false);
    EXPECT_TRUE(dt2.isValid());
    EXPECT_EQ(dt1.year(), dt2.year());
    EXPECT_EQ(dt1.month(), dt2.month());
    EXPECT_EQ(dt1.day(), dt2.day());
}

TEST(DateTimeIntegrationTest, LocalUtcTimestampDifference) {
    DateTime dt_local(2026, 6, 29, 12, 0, 0, 0, 1, true);
    DateTime dt_utc(2026, 6, 29, 12, 0, 0, 0, 1, false);

    Duration diff = dt_local.timestamps() - dt_utc.timestamps();
    EXPECT_NE(diff, 0);
    EXPECT_LT(std::abs(diff), 24 * 3600000LL);
}

// =============================================================================
// formatStdTime Tests
// =============================================================================

TEST(FormatStdTimeTest, Basic) {
    EXPECT_EQ(formatStdTime(0), "0:00:00");
    EXPECT_EQ(formatStdTime(1000), "0:00:01");
    EXPECT_EQ(formatStdTime(60000), "0:01:00");
    EXPECT_EQ(formatStdTime(3600000), "1:00:00");
    EXPECT_EQ(formatStdTime(3661000), "1:01:01");
    EXPECT_EQ(formatStdTime(86399000), "23:59:59");
}

TEST(FormatStdTimeTest, WithMilliseconds) {
    EXPECT_EQ(formatStdTime(0, true), "0:00:00.000");
    EXPECT_EQ(formatStdTime(1234, true), "0:00:01.234");
    EXPECT_EQ(formatStdTime(60000, true), "0:01:00.000");
    EXPECT_EQ(formatStdTime(3661123, true), "1:01:01.123");
}

TEST(FormatStdTimeTest, LargeValues) {
    EXPECT_EQ(formatStdTime(86400000), "0:00:00");
    EXPECT_EQ(formatStdTime(90061000), "1:01:01");
}

// =============================================================================
// formatTime Tests
// =============================================================================

TEST(FormatTimeTest, Basic) {
    EXPECT_EQ(formatTime("dd:HH:mm:ss", 0), "00:00:00:00");
    EXPECT_EQ(formatTime("dd:HH:mm:ss", 3661000), "00:01:01:01");
    EXPECT_EQ(formatTime("dd:HH:mm:ss", 90061000), "01:01:01:01");
}

TEST(FormatTimeTest, WithMilliseconds) {
    EXPECT_EQ(formatTime("HH:mm:ss.SSS", 3661123), "01:01:01.123");
}

TEST(FormatTimeTest, SingleDigitFormats) {
    EXPECT_EQ(formatTime("H:m:s", 3661000), "1:1:1");
    EXPECT_EQ(formatTime("H:m:s", 0), "0:0:0");
}

TEST(FormatTimeTest, EscapeCharacter) {
    EXPECT_EQ(formatTime("\\d\\H", 3661000), "dH");
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}