#include <unity.h>
#include "SensorLogic.hpp"

using namespace app;

void setUp() {}
void tearDown() {}

void test_zero_lux()
{
    TEST_ASSERT_EQUAL_UINT8(0, lightIntensityFromLux(0));
}

void test_below_one_percent()
{
    TEST_ASSERT_EQUAL_UINT8(0, lightIntensityFromLux(20));
}

void test_one_percent()
{
    TEST_ASSERT_EQUAL_UINT8(1, lightIntensityFromLux(21));
}

void test_quarter_intensity()
{
    TEST_ASSERT_EQUAL_UINT8(25, lightIntensityFromLux(512));
}

void test_half_intensity()
{
    TEST_ASSERT_EQUAL_UINT8(50, lightIntensityFromLux(1024));
}

void test_below_maximum()
{
    TEST_ASSERT_EQUAL_UINT8(99, lightIntensityFromLux(2047));
}

void test_maximum_intensity()
{
    TEST_ASSERT_EQUAL_UINT8(100, lightIntensityFromLux(2048));
}

void test_above_maximum()
{
    TEST_ASSERT_EQUAL_UINT8(100, lightIntensityFromLux(2049));
}

void test_extreme_lux()
{
    TEST_ASSERT_EQUAL_UINT8(100, lightIntensityFromLux(UINT32_MAX));
}

void test_both_sensors_valid()
{
    TEST_ASSERT_TRUE(sensorReadingsValid(true, true));
}

void test_temperature_failed()
{
    TEST_ASSERT_FALSE(sensorReadingsValid(false, true));
}

void test_light_failed()
{
    TEST_ASSERT_FALSE(sensorReadingsValid(true, false));
}

void test_both_sensors_failed()
{
    TEST_ASSERT_FALSE(sensorReadingsValid(false, false));
}

int main()
{
    UNITY_BEGIN();

    RUN_TEST(test_zero_lux);
    RUN_TEST(test_below_one_percent);
    RUN_TEST(test_one_percent);
    RUN_TEST(test_quarter_intensity);
    RUN_TEST(test_half_intensity);
    RUN_TEST(test_below_maximum);
    RUN_TEST(test_maximum_intensity);
    RUN_TEST(test_above_maximum);
    RUN_TEST(test_extreme_lux);
    RUN_TEST(test_both_sensors_valid);
    RUN_TEST(test_temperature_failed);
    RUN_TEST(test_light_failed);
    RUN_TEST(test_both_sensors_failed);

    return UNITY_END();
}