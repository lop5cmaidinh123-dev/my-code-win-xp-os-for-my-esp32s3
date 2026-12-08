#pragma once

#include <Arduino.h>

bool blockCraftInit();
void blockCraftTick(uint32_t now);
void blockCraftCopyFrame(uint16_t* destination, uint16_t width, uint16_t height);
void blockCraftTouchDown(int x, int y, uint32_t now);
void blockCraftTouchMove(int x, int y, uint32_t now);
void blockCraftTouchUp(int x, int y, uint32_t now);
void blockCraftStop();
