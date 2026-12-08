#pragma once

#include <Arduino.h>

bool cityGameStart();
void cityGameTick(uint32_t now);
void cityGameRender(uint16_t* destination, uint16_t width, uint16_t height);
void cityGameTouchDown(int x, int y, uint32_t now);
void cityGameTouchMove(int x, int y, uint32_t now);
void cityGameTouchUp();
