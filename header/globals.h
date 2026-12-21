#pragma once

#ifndef GLOBALS_H
#define GLOBALS_H

enum Const_Window
{
    WINDOW_WIDTH = 1600,
    WINDOW_HEIGHT = 900

//   WINDOW_WIDTH = 1600,
//   WINDOW_HEIGHT = 1024

//   WINDOW_WIDTH  = 1920,
//   WINDOW_HEIGHT = 1080
};

enum Const_Window_Position
{
   WINDOW_POSITION_X = 0,
   WINDOW_POSITION_Y = 0
};

static float const SCALE_FACTOR = WINDOW_WIDTH/1920.0f;

static float const PI = 3.141593f;
static float const PI2 = 6.283185f;

static float const START_SPEED    = 100.0f;
static float const ROTATION_SPEED = 1.25f;

#endif
