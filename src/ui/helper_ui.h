#ifndef HELPER_UI
#define HELPER_UI

#include<Arduino.h>
#include<TFT_eSPI.h>

class helper_ui{
    private:
        TFT_eSPI* tft;
        void drawBmp(const char *filename, int16_t x, int16_t y);
        void drawBmpCentered(const char *filename, int centerX, int centerY, int radius);
        void drawBmpCropped(fs::File &bmpFile, int drawX, int drawY, int drawWidth, int drawHeight, 
                       int bmpWidth, int bmpHeight, int startX, int startY);
        void drawCustomLogo(int x, int y, int r);
        bool isPointInCircle(int x, int y, int centerX, int centerY, int radius);
        void bmpDraw(fs::File &bmpFile, int16_t x, int16_t y); 
        uint16_t read16(fs::File &f);
        uint32_t read32(fs::File &f);

    public:
            helper_ui(TFT_eSPI* tft_instance);
            void draw_clock(int x, int y, int r, int H = 5, int m = 33, int s = 22);
            void show_logo(int x, int y, int r);
            void show_gyro(int x, int y, int r, int v = 18);
            void show_temp(int x, int y, int r, int v = 30);
            void show_date(int x, int y, int r, String month = "OCT", String date = "30", String Year = "2025");
            void resetTextSettings();
};

#endif