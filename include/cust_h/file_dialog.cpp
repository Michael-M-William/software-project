#include "file_dialog.h"
#include"ui_state.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>

std::string open_file_dialog() {
    char file[MAX_PATH] = "";

    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner   = GetActiveWindow();     
    ofn.lpstrFilter = "Images (*.png;*.jpg;*.jpeg;*.bmp;*.tga)\0*.png;*.jpg;*.jpeg;*.bmp;*.tga\0";// the supported extentions 
    ofn.lpstrFile   = file;
    ofn.nMaxFile    = MAX_PATH;
    ofn.Flags       = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) return file;
    return "";
}
#else
#endif


#ifdef _WIN32
std::string save_file_dialog(int type) {
    char file[MAX_PATH] = "";

    snprintf(file, MAX_PATH, "%s", "from the koshk");

    OPENFILENAMEA ofn = {};
    ofn.lStructSize  = sizeof(ofn);
    ofn.hwndOwner    = GetActiveWindow();
    ofn.lpstrFilter  = "PNG Image (*.png)\0*.png\0JPEG Image (*.jpg;*.jpeg)\0*.jpg;*.jpeg\0BMP Image (*.bmp)\0*.bmp\0";
    ofn.nFilterIndex = type;
    ofn.lpstrFile    = file;
    ofn.nMaxFile     = MAX_PATH;
    if (type == png) {
        ofn.lpstrDefExt = "png";
    } else if (type == jpg) {
        ofn.lpstrDefExt = "jpg";
    } else if (type == bmp) {
        ofn.lpstrDefExt = "bmp";
    }
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetSaveFileNameA(&ofn)) return std::string(file);
    return "";
}
#endif