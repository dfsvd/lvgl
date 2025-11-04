#include "./log.h"
#include "../lvgl/lvgl.h"
#include "../lvgl/src/widgets/msgbox/lv_msgbox.h"
#include <string.h>
static lv_obj_t *login_screen;
static lv_obj_t *login_comment;
static lv_obj_t *username_ta;
static lv_obj_t *password_ta;
static lv_obj_t *keyboard;    // 声明键盘对象
static lv_obj_t *main_screen; // 🌟 新增：主屏幕对象
extern const lv_font_t SiYuanHeiTi_Normal_16;
#define LOGIN_CONTENT_ORIGINAL_Y 80
#define LOGIN_CONTENT_OFFSET -50 // 向上移动 40 像素，y 坐标减小

static void set_y_offset(void *obj, int32_t v) {
  // 这是一个 LVGL 动画回调函数，用于设置对象的 Y 偏移
  lv_obj_set_y(obj, v);
}
// 设置键盘事件
static void ta_event_cb(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t *ta = lv_event_get_target(e);

  if (code == LV_EVENT_CLICKED || code == LV_EVENT_FOCUSED) {
    // 当文本框被点击或获得焦点时
    if (keyboard != NULL) {

      if (lv_obj_get_y(login_comment) >=
          (LOGIN_CONTENT_ORIGINAL_Y + LOGIN_CONTENT_OFFSET)) {

        // 键盘出现：内容区向上移动 40 像素
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, login_comment);
        lv_anim_set_exec_cb(&a, set_y_offset);
        lv_anim_set_time(&a, 300);

        // 动画起始值：当前 Y 坐标
        // 动画结束值：目标 Y 坐标 (80 - 40 = 40)
        lv_anim_set_values(&a, lv_obj_get_y(login_comment),
                           LOGIN_CONTENT_ORIGINAL_Y + LOGIN_CONTENT_OFFSET);
        lv_anim_start(&a);
      }

      // 将键盘连接到当前的文本框
      lv_keyboard_set_textarea(keyboard, ta);
      // 确保键盘可见
      lv_obj_clear_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
      // 确保键盘始终位于最上层
      lv_obj_move_foreground(keyboard);
    }
  } else if (code == LV_EVENT_DEFOCUSED) {
  } else if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) {
    // 当用户点击键盘上的“确定”或“取消”键时
    if (keyboard != NULL) {
      lv_anim_t a;
      lv_anim_init(&a);
      lv_anim_set_var(&a, login_comment);
      lv_anim_set_exec_cb(&a, set_y_offset); // 使用自定义的 Y 偏移设置函数
      lv_anim_set_time(&a, 300);             // 动画时间 300ms

      // 动画起始值：当前 Y 坐标（可能已经移动到 -40 偏移）
      // 动画结束值：原始对齐后的 Y 坐标 (0, 80) 中的 Y 坐标
      // 注意：lv_obj_align 后的 Y 坐标是 80（LV_ALIGN_TOP_MID, 0, 80）
      lv_anim_set_values(&a, lv_obj_get_y(login_comment), 80);
      lv_anim_start(&a);

      // 断开连接和隐藏键盘... (保持不变)
      lv_keyboard_set_textarea(keyboard, NULL);
      lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
      lv_obj_clear_state(ta, LV_STATE_FOCUSED);
    }
  }
}

// 🌟 新增：主屏幕创建函数 (成功后切换到这个屏幕)
void create_main_screen(void) {
  main_screen = lv_obj_create(NULL);
  lv_obj_set_size(main_screen, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(main_screen, lv_color_hex(0x00AADD), LV_PART_MAIN);

  lv_obj_t *label = lv_label_create(main_screen);
  lv_label_set_text(label, "登录成功！欢迎进入主界面");
  lv_obj_set_style_text_font(label, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);
  lv_obj_center(label);
}
static void msgbox_close_cb(lv_event_t *e) {
  // 获取 USER_DATA (即我们在 lv_obj_add_event_cb 中传入的 mbox 对象)
  lv_obj_t *mbox_to_close = (lv_obj_t *)lv_event_get_user_data(e);

  // 安全地删除消息框对象
  if (mbox_to_close) {
    lv_obj_del(mbox_to_close);
  }
}
static void show_message_box(const char *title, const char *text) {
  // 1. 创建消息框本体
  lv_obj_t *mbox = lv_msgbox_create(NULL);

  // 2. 设置消息框标题：使用 lv_msgbox_add_title
  lv_obj_t *title_label = lv_msgbox_add_title(mbox, title);
  // 仅设置字体，因为 lv_msgbox_add_title 返回的就是标签对象
  lv_obj_set_style_text_font(title_label, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);

  // 3. 设置消息框内容文本：使用 lv_msgbox_add_text
  lv_obj_t *text_label = lv_msgbox_add_text(mbox, text);
  lv_obj_set_style_text_font(text_label, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);

  // 4. 添加按钮：使用 lv_msgbox_add_footer_button
  lv_obj_t *ok_btn = lv_msgbox_add_footer_button(mbox, "确定");

  // (可选) 为按钮添加一个关闭消息框的事件
  lv_obj_add_event_cb(ok_btn, msgbox_close_cb, LV_EVENT_CLICKED, mbox);

  // 5. 居中显示
  lv_obj_center(mbox);
}

static void login_btn_event_cb(lv_event_t *e) {
  // 1. 获取输入内容
  // lv_textarea_get_text 返回的是指向内部缓冲区的指针，无需释放
  const char *username_input = lv_textarea_get_text(username_ta);
  const char *password_input = lv_textarea_get_text(password_ta);

  // 2. 固定验证逻辑
  const char *correct_username = "admin";
  const char *correct_password = "root";

  if (strcmp(username_input, correct_username) == 0 &&
      strcmp(password_input, correct_password) == 0) {

    // 3a. 登录成功

    // 确保内容区回归原始位置 (如果它还在偏移状态)
    if (lv_obj_get_y(login_comment) < LOGIN_CONTENT_ORIGINAL_Y) {
      lv_anim_t a;
      lv_anim_init(&a);
      lv_anim_set_var(&a, login_comment);
      lv_anim_set_exec_cb(&a, set_y_offset);
      lv_anim_set_time(&a, 300);
      lv_anim_set_values(&a, lv_obj_get_y(login_comment),
                         LOGIN_CONTENT_ORIGINAL_Y);
      lv_anim_start(&a);
    }

    // 隐藏键盘和清除焦点
    if (keyboard != NULL && !lv_obj_has_flag(keyboard, LV_OBJ_FLAG_HIDDEN)) {
      lv_keyboard_set_textarea(keyboard, NULL);
      lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_clear_state(username_ta, LV_STATE_FOCUSED);
    lv_obj_clear_state(password_ta, LV_STATE_FOCUSED);

    // 切换到主屏幕
    create_main_screen();
    lv_disp_load_scr(main_screen);

  } else {
    // 3b. 登录失败
    show_message_box(
        "登录失败", "用户名或密码不正确！\n(请尝试 用户名: admin, 密码: root)");
  }
}

void create_login_screen(void) {
  login_screen = lv_obj_create(NULL);
  // NULL 表示创建一个新的屏幕
  lv_obj_set_size(login_screen, LV_HOR_RES, LV_VER_RES);
  // 设置屏幕大小为显示器尺寸
  lv_obj_clear_flag(login_screen, LV_OBJ_FLAG_SCROLLABLE);
  // 禁用滚动
  lv_obj_set_style_bg_color(login_screen, lv_color_hex(0xeeeeee), LV_PART_MAIN);
  // 设置背景颜色
  lv_disp_load_scr(login_screen);
  // 将新创建的屏幕加载到显示器上
  // 登录界面的内容区
  // 宽680 高350 顶部居中往y偏移80 颜色绿色 30的圆角 2的边框
  // 上下边距10左右边距20
  login_comment = lv_obj_create(login_screen);
  lv_obj_set_size(login_comment, 680, 350);
  lv_obj_align(login_comment, LV_ALIGN_TOP_MID, 0, 80);
  lv_obj_set_style_bg_color(login_comment, lv_color_hex(0x33dd33),
                            LV_PART_MAIN);
  lv_obj_set_style_radius(login_comment, 30, LV_PART_MAIN);
  lv_obj_set_style_border_width(login_comment, 2, LV_PART_MAIN);
  lv_obj_set_style_border_color(login_comment, lv_color_hex(0x228811),
                                LV_PART_MAIN);
  lv_obj_set_style_pad_top(login_comment, 10, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(login_comment, 10, LV_PART_MAIN);
  lv_obj_set_style_pad_left(login_comment, 20, LV_PART_MAIN);
  lv_obj_set_style_pad_right(login_comment, 20, LV_PART_MAIN);

  // 1. 设置 login_comment 为 Flex 容器，并设置布局参数
  // 启用 Flex 布局
  lv_obj_set_layout(login_comment, LV_LAYOUT_FLEX);
  // 设置流向为 "一列，不包裹"
  lv_obj_set_flex_flow(login_comment, LV_FLEX_FLOW_COLUMN);
  // 设置 Flex 主轴（垂直方向）的对齐方式为居中
  lv_obj_set_flex_align(login_comment, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  // 设置元素之间的间距
  lv_obj_set_style_pad_row(login_comment, 20, LV_PART_MAIN);

  // 2. 添加 "用户登录" 标题标签
  // -----------------------------------------------------------
  lv_obj_t *title_label = lv_label_create(login_comment);
  lv_label_set_text(title_label, "用户登录");
  lv_obj_set_style_text_font(title_label, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);
  // 设置标题标签的对齐方式在交叉轴（水平方向）上居中
  lv_obj_set_style_align(title_label, LV_ALIGN_CENTER, 0);

  // 3. 添加 "用户名框"
  // -----------------------------------------------------------
  username_ta = lv_textarea_create(login_comment);
  lv_obj_set_size(username_ta, lv_pct(80), LV_SIZE_CONTENT);
  lv_textarea_set_placeholder_text(username_ta, "请输入用户名");
  lv_obj_set_style_text_font(username_ta, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);
  // 让 Textarea 在 Flex 布局中水平居中
  lv_obj_set_style_align(username_ta, LV_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(username_ta, ta_event_cb, LV_EVENT_ALL, NULL);

  // 4. 添加 "密码框"
  // -----------------------------------------------------------
  password_ta = lv_textarea_create(login_comment);
  lv_obj_set_size(password_ta, lv_pct(80), LV_SIZE_CONTENT);
  lv_textarea_set_placeholder_text(password_ta, "请输入密码");
  lv_textarea_set_password_mode(password_ta, true); // 设置为密码模式
  lv_obj_set_style_text_font(password_ta, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);
  // 让 Textarea 在 Flex 布局中水平居中
  lv_obj_set_style_align(password_ta, LV_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(password_ta, ta_event_cb, LV_EVENT_ALL, NULL);
  lv_textarea_set_password_show_time(password_ta, 0);

  // 5. 添加 "忘记密码 / 立即注册" 行（使用一个新的 Flex 容器）
  // -----------------------------------------------------------
  lv_obj_t *link_container = lv_obj_create(login_comment);
  lv_obj_remove_style_all(link_container); // 移除背景、边框、内边距等默认样式
  lv_obj_set_size(link_container, lv_pct(80),
                  LV_SIZE_CONTENT); // 宽度与输入框一致
  // 设置为 Flex 布局，水平排列
  // 启用 Flex 布局
  lv_obj_set_layout(link_container, LV_LAYOUT_FLEX);
  // 设置流向为 "一行，不包裹"
  lv_obj_set_flex_flow(link_container, LV_FLEX_FLOW_ROW);
  // 设置主轴对齐方式：元素之间留出最大空间，实现左右对齐
  lv_obj_set_flex_flow(link_container, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(link_container, LV_FLEX_ALIGN_SPACE_BETWEEN,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  // a. 忘记密码 标签 (左侧)
  lv_obj_t *forgot_label = lv_label_create(link_container);
  lv_label_set_text(forgot_label, "忘记密码");
  lv_obj_set_style_text_font(forgot_label, &SiYuanHeiTi_Normal_16,
                             LV_PART_MAIN);
  lv_obj_set_style_text_color(forgot_label, lv_color_make(0x00, 0x00, 0xFF),
                              LV_PART_MAIN);

  // b. 立即注册 标签 (右侧)
  lv_obj_t *register_label = lv_label_create(link_container);
  lv_label_set_text(register_label, "立即注册");
  lv_obj_set_style_text_font(register_label, &SiYuanHeiTi_Normal_16,
                             LV_PART_MAIN);

  // 6. 添加 "登录按钮"
  // -----------------------------------------------------------
  lv_obj_t *login_btn = lv_btn_create(login_comment);
  lv_obj_set_size(login_btn, lv_pct(80), 50);
  // 让按钮在 Flex 布局中水平居中
  lv_obj_set_style_align(login_btn, LV_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(login_btn, login_btn_event_cb, LV_EVENT_CLICKED, NULL);
  // 按钮内的标签
  lv_obj_t *btn_label = lv_label_create(login_btn);
  lv_label_set_text(btn_label, "登 录");
  lv_obj_set_style_text_font(btn_label, &SiYuanHeiTi_Normal_16, LV_PART_MAIN);
  lv_obj_center(btn_label); // 标签在按钮内部居中

  // 创建虚拟键盘
  // 将键盘创建在屏幕上
  keyboard = lv_keyboard_create(login_screen);
  // 设置键盘的大小和位置（通常放在屏幕底部）
  lv_obj_set_size(keyboard, LV_HOR_RES, LV_VER_RES * 2 / 7);
  lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
  // 初始状态隐藏键盘
  lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
}
