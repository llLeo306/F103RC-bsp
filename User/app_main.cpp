#include "app_main.h"

#include "app_framework.hpp"
#include "cdc_uart.hpp"
#include "flash_map.hpp"
#include "libxr.hpp"
#include "main.h"
#include "stm32_adc.hpp"
#include "stm32_can.hpp"
#include "stm32_canfd.hpp"
#include "stm32_dac.hpp"
#include "stm32_flash.hpp"
#include "stm32_gpio.hpp"
#include "stm32_i2c.hpp"
#include "stm32_power.hpp"
#include "stm32_pwm.hpp"
#include "stm32_spi.hpp"
#include "stm32_timebase.hpp"
#include "stm32_uart.hpp"
#include "stm32_usb_dev.hpp"
#include "stm32_watchdog.hpp"

using namespace LibXR;

/* User Code Begin 1 */
#include "debug/swd_general_gpio.hpp"
#include "usb/device/dap/daplink_v2.hpp"
/* User Code End 1 */
// NOLINTBEGIN
// clang-format off
/* External HAL Declarations */
extern PCD_HandleTypeDef hpcd_USB_FS;
extern UART_HandleTypeDef huart1;

/* DMA Resources */
// static uint8_t usart1_tx_buf[128];
// static uint8_t usart1_rx_buf[128];
static uint8_t usb_fs_ep0_in_buf[128];
static uint8_t usb_fs_ep0_out_buf[128];
static uint8_t usb_fs_ep1_in_buf[128]; 
static uint8_t usb_fs_ep1_out_buf[128];
static uint8_t usb_fs_ep2_in_buf[128];
static uint8_t usb_fs_ep2_out_buf[128];
static uint8_t usb_fs_ep3_in_buf[16];

extern "C" void app_main(void) {
  // clang-format on
  // NOLINTEND
  /* User Code Begin 2 */
  using Pintype = LibXR::STM32GPIO;
  using Swdprobe = LibXR::Debug::SwdGeneralGPIO<Pintype, Pintype>;

  /* User Code End 2 */
  // clang-format off
  // NOLINTBEGIN
  STM32Timebase timebase;
  PlatformInit();
  STM32PowerManager power_manager;

  /* GPIO Configuration */
  STM32GPIO SWDIO(SWDIO_GPIO_Port, SWDIO_Pin);
  STM32GPIO SWCLK(SWCLK_GPIO_Port, SWCLK_Pin);
  STM32GPIO LED(LED_GPIO_Port, LED_Pin);



  // STM32UART usart1(&huart1,
  //             usart1_rx_buf, usart1_tx_buf, 5);
  Swdprobe probe(SWCLK, SWDIO, 1u, 1'000'000u);
  // usart1.SetConfig({
  //     .baudrate = 115200,
  //     .parity = LibXR::UART::Parity::NO_PARITY,
  //     .data_bits = 8,
  //     .stop_bits = 1,
  // });
  LED.SetConfig({.direction = LibXR::GPIO::Direction::OUTPUT_PUSH_PULL,
                 .pull = LibXR::GPIO::Pull::NONE});
  LibXR::Semaphore sem(0);
  LibXR::WriteOperation op(sem);
  static constexpr auto USB_FS_LANG_PACK = LibXR::USB::DescriptorStrings::MakeLanguagePack(LibXR::USB::DescriptorStrings::Language::EN_US, "QDU-Future", "CMSIS-DAP", "QDU-Future-CMSIS-DAP-89ABCDEF0123456701234567");
  LibXR::USB::DapLinkV2Class daplink_v2(probe,nullptr,
      LibXR::USB::Endpoint::EPNumber::EP_AUTO,
      LibXR::USB::Endpoint::EPNumber::EP_AUTO);
  LibXR::USB::CDCUart cdc;
=
  STM32USBDeviceDevFs usb_fs(
      &hpcd_USB_FS,
      {
          {usb_fs_ep0_in_buf, usb_fs_ep0_out_buf, 64, 64},
          {usb_fs_ep1_in_buf, usb_fs_ep1_out_buf, 128, 128},
          {usb_fs_ep2_in_buf, usb_fs_ep2_out_buf, 16, 16},
          {usb_fs_ep3_in_buf, 8, true},
      },
      USB::DeviceDescriptor::PacketSize0::SIZE_64,
      0x0D28, 0x2040, 0x0201,
      {&USB_FS_LANG_PACK},
      {{&daplink_v2,&cdc}},
      {reinterpret_cast<void *>(UID_BASE), 12}
  );

  /* Terminal Configuration */


  LibXR::HardwareContainer peripherals{
    LibXR::Entry<LibXR::PowerManager>({power_manager, {"power_manager"}}),
    LibXR::Entry<LibXR::GPIO>({SWDIO, {"SWDIO"}}),
    LibXR::Entry<LibXR::GPIO>({SWCLK, {"SWCLK"}}),
    LibXR::Entry<LibXR::GPIO>({LED, {"LED"}}),
    // LibXR::Entry<LibXR::UART>({usart1, {"usart1"}}),
  };

  // clang-format on
  // NOLINTEND
  /* User Code Begin 3 */
  usb_fs.Init(false);
    HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 1, 0); 
  HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
  usb_fs.Start(false);
  probe.LineReset();
  probe.EnterSwd();

  while (true) {
    Thread::Sleep(1000);
    static bool led_state = false;
    led_state = !led_state;
    LED.Write(led_state);
  }
  /* User Code End 3 */
}