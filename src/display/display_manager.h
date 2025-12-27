#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "config.h"
#include "objects.h"
#include "ui/helper_ui.h"

class display_manager{
    private:
        TFT_eSPI tft = TFT_eSPI();
        helper_ui tft_helper;
        bool display_on;
        static const int block_center[5][2];
        static const int block_radius[5];

    public:
        display_manager();
        bool begin();
        void block_1(String a);
        void block_2(String b);
        void block_3(String c);
        void block_4(String d);
        void block_5(String e);
        void wake();
        void sleep();
        void clear();
};

#endif