
#include <unity.h>
#include "PlugLogic.hpp"

void setUp(void) {}
void tearDown(void) {}

// Relay polarity

void test_relay_on()
{
    TEST_ASSERT_EQUAL_INT(
        0, app::plugOutputLevel(true, true));
}

void test_relay_off()
{
    TEST_ASSERT_EQUAL_INT(
        1, app::plugOutputLevel(false, true));
}

// LED polarity

void test_led_on()
{
    TEST_ASSERT_EQUAL_INT(
        1, app::plugOutputLevel(true, false));
}

void test_led_off()
{
    TEST_ASSERT_EQUAL_INT(
        0, app::plugOutputLevel(false, false));
}

// Power toggle

void test_toggle_off_to_on()
{
    TEST_ASSERT_TRUE(app::togglePlugPower(false));
}

void test_toggle_on_to_off()
{
    TEST_ASSERT_FALSE(app::togglePlugPower(true));
}

// Button detection

void test_button_pressed()
{
    TEST_ASSERT_FALSE(app::buttonReleased(true, false));
}

void test_button_held()
{
    TEST_ASSERT_FALSE(app::buttonReleased(false, false));
}

void test_button_released()
{
    TEST_ASSERT_TRUE(app::buttonReleased(false, true));
}

void test_button_idle()
{
    TEST_ASSERT_FALSE(app::buttonReleased(true, true));
}

// Wi-Fi reset threshold

void test_short_press()
{
    TEST_ASSERT_FALSE(app::isWifiResetPress(4999, 5000));
}

void test_exact_reset_threshold()
{
    TEST_ASSERT_TRUE(app::isWifiResetPress(5000, 5000));
}

void test_long_press()
{
    TEST_ASSERT_TRUE(app::isWifiResetPress(6000, 5000));
}

// Run all unit tests

int run_tests()
{
    UNITY_BEGIN();

    RUN_TEST(test_relay_on);
    RUN_TEST(test_relay_off);

    RUN_TEST(test_led_on);
    RUN_TEST(test_led_off);

    RUN_TEST(test_toggle_off_to_on);
    RUN_TEST(test_toggle_on_to_off);

    RUN_TEST(test_button_pressed);
    RUN_TEST(test_button_held);
    RUN_TEST(test_button_released);
    RUN_TEST(test_button_idle);

    RUN_TEST(test_short_press);
    RUN_TEST(test_exact_reset_threshold);
    RUN_TEST(test_long_press);

    return UNITY_END();
}

// Compatible with ESP-IDF and native environments

#ifdef ESP_PLATFORM

extern "C" void app_main(void)
{
    run_tests();
}

#else

int main()
{
    return run_tests();
}

#endif
