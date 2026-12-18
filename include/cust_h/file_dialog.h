#pragma once
#include <string>

// بتفتح نافذة اختيار صورة، وبترجع المسار (أو string فاضي لو المستخدم لغى)
std::string open_file_dialog();
std::string save_file_dialog(int type = 0);