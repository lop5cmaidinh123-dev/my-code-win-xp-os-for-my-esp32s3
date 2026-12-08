#pragma once

#include <lvgl.h>

bool pcControlBegin();
void pcControlInitialize(lv_obj_t* parent);
void pcControlOpen();
void pcControlTick();
bool pcControlHandleTouch(int x, int y, bool touched);
