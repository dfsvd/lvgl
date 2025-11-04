
/**
 * @file main
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include <stdlib.h>
#include <unistd.h>

#include "lv_conf.h"
#include "lvgl/demos/lv_demos.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/lvgl.h"

#include "./myCode/log.h"

static const wchar_t *title =
    L"百问网LVGL课程案例  © Copyright 2024, Shenzhen Baiwenwang Technology "
    L"Co., Ltd.   https://www.100ask.net | https://lvgl.100ask.net";

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                     LPSTR szCmdLine, int nCmdShow) {
  /*Initialize LVGL*/
  lv_init();

  lv_display_t *display =
      lv_windows_create_display(title, 1024, 600, 100, FALSE, FALSE);
  lv_windows_acquire_pointer_indev(display);
  // 登录
  create_login_screen();
  while (1) {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    lv_task_handler();
    usleep(5000); /*Just to let the system breath*/
  }
  return 0;
}
