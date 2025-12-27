#include "helper_ui.h"
// #include "Fonts/GFXFF/FreeMono18pt7b.h"
// #include "Fonts/GFXFF/FreeSans9pt7b.h"
// #include "Fonts/GFXFF/FreeSerif12pt7b.h"
#include <FS.h>
#include <SPIFFS.h>

helper_ui::helper_ui(TFT_eSPI* tft_i){
    this->tft = tft_i;
}

void helper_ui::resetTextSettings() {
    tft->setTextFont(1);  // Reset to default font
    tft->setTextSize(1);  // Reset to default size
    tft->setTextColor(TFT_WHITE, TFT_BLACK); // Reset to default colors
}

void helper_ui::draw_clock(int x, int y, int r, int H, int m, int s){
    // Clean retro look
    tft->fillCircle(x, y, r, TFT_BLACK);
    tft->drawCircle(x, y, r, TFT_WHITE);
    
    // Only 4 main markers (12, 3, 6, 9)
    for (int i = 0; i < 12; i += 3) {
        float angle = i * 30 * PI / 180.0;
        int markerLength = 10;
        
        int x1 = x + (r - markerLength) * cos(angle);
        int y1 = y + (r - markerLength) * sin(angle);
        int x2 = x + (r - 2) * cos(angle);
        int y2 = y + (r - 2) * sin(angle);
        
        tft->drawLine(x1, y1, x2, y2, TFT_WHITE);
    }
    
    // Add retro-style numbers
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->setTextSize(1);
    
    for (int i = 1; i <= 12; i++) {
        float angle = (i * 30 - 90) * PI / 180.0; // -90° to start at top (12 o'clock)
        int numberRadius = r - 20; // Position numbers inside the markers
        
        int numX = x + numberRadius * cos(angle);
        int numY = y + numberRadius * sin(angle);
        
        // Adjust for text centering
        String numStr = String(i);
        int textWidth = tft->textWidth(numStr);
        int textHeight = tft->fontHeight();
        
        numX -= textWidth / 2;
        numY += textHeight / 3; // Adjust vertical centering
        
        tft->drawString(numStr, numX, numY);
    }
    
    // Calculate angles
    float hourAngle = ((H % 12) * 30 + m * 0.5) * PI / 180.0;
    float minAngle = (m * 6) * PI / 180.0;
    float secAngle = (s * 6) * PI / 180.0;
    
    // Draw hands with different thickness effects
    // Hour hand (short, thick)
    int hourLen = r * 0.45;
    int hourX = x + hourLen * sin(hourAngle);
    int hourY = y - hourLen * cos(hourAngle);
    tft->drawLine(x, y, hourX, hourY, TFT_WHITE);
    
    // Minute hand (medium)
    int minLen = r * 0.65;
    int minX = x + minLen * sin(minAngle);
    int minY = y - minLen * cos(minAngle);
    tft->drawLine(x, y, minX, minY, TFT_WHITE);
    
    // Second hand (thin, red)
    int secLen = r * 0.8;
    int secX = x + secLen * sin(secAngle);
    int secY = y - secLen * cos(secAngle);
    tft->drawLine(x, y, secX, secY, TFT_RED);
    
    // Simple center dot
    tft->fillCircle(x, y, 3, TFT_WHITE);
    
    resetTextSettings();
}

void helper_ui::show_logo(int x, int y, int r){
    // Draw outer circle
    tft->drawCircle(x, y, r, TFT_BLACK);
    
    // Draw BMP image centered and cropped to fit circle
    if (SPIFFS.begin(true)) {
        drawBmpCentered("/logo/logo.bmp", x, y, r);
    } else {
        // Fallback if SPIFFS fails
        drawCustomLogo(x, y, r);
    }
    
    resetTextSettings();
}

void helper_ui::show_gyro(int x, int y, int r, int v){
    // Draw outer circle
    tft->fillCircle(x, y, r, TFT_BLACK);
    tft->drawCircle(x, y, r, TFT_WHITE);
    
    // Draw inner circles for reference
    tft->drawCircle(x, y, r-2, TFT_DARKGREY);
    tft->drawCircle(x, y, r/2, TFT_DARKGREY);
    
    // Draw crosshair
    tft->drawLine(x - r, y, x + r, y, TFT_DARKGREY); // Horizontal
    tft->drawLine(x, y - r, x, y + r, TFT_DARKGREY); // Vertical
    
    // Draw degree markers (every 30 degrees)
    for (int angle = 0; angle < 360; angle += 30) {
        float rad = angle * PI / 180.0;
        int x1 = x + (r-5) * cos(rad);
        int y1 = y + (r-5) * sin(rad);
        int x2 = x + r * cos(rad);
        int y2 = y + r * sin(rad);
        tft->drawLine(x1, y1, x2, y2, TFT_WHITE);
    }
    
    // Calculate needle position based on value (v)
    // Normalize value to 0-360 degrees
    int needleAngle = v % 360;
    float rad = needleAngle * PI / 180.0;
    
    // Draw needle
    int needleX = x + (r-10) * cos(rad);
    int needleY = y + (r-10) * sin(rad);
    tft->drawLine(x, y, needleX, needleY, TFT_RED);
    
    // Draw needle circle at center
    tft->fillCircle(x, y, 3, TFT_RED);
    
    // Display value text
    String valueStr = String(v) + "°";
    tft->setFreeFont(&FreeSans9pt7b);
    int textWidth = tft->textWidth(valueStr);
    int textHeight = tft->fontHeight();
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->drawString(valueStr, x - textWidth/2, y + r + 5);
    resetTextSettings();
}

void helper_ui::show_temp(int x, int y, int r, int v){
    // tft->drawCircle(x, y, r, TFT_WHITE);
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->setTextSize(2);
    String data = "Hi..";

    int dataHeight = tft->fontHeight();
    int dataWidth = tft->textWidth(data);
    int currentY = y - dataHeight / 2;
    tft->drawString(data, x - dataWidth/2, currentY);
    resetTextSettings();

}

void helper_ui::show_date(int x, int y, int r, String month, String date, String year){
    // tft->drawCircle(x, y, r, TFT_WHITE);

    // int dateY = y - 10;
    // int monthY = y + 5;
    // int yearY = y + 25;
    // tft->setFreeFont(&FreeMono18pt7b);
    tft->setTextSize(3);
    int dateHeight = tft->fontHeight();
    int dateWidth = tft->textWidth(date);

    // tft->setFreeFont(&FreeSans9pt7b);
    tft->setTextSize(1);
    int monthHeight = tft->fontHeight();
    int monthWidth = tft->textWidth(month);
    int yearHeight = tft->fontHeight();
    int yearWidth = tft->textWidth(year);

    int totalTextHeight = dateHeight + monthHeight + yearHeight + 10;
    int currentY = y - totalTextHeight / 2;

    tft->setTextSize(3);
    tft->setTextColor(TFT_WHITE, TFT_BLACK);
    tft->drawString(date, x - dateWidth/2, currentY);
    currentY += dateHeight + 5;

    tft->setTextSize(1);
    tft->setTextColor(TFT_CYAN, TFT_BLACK);
    tft->drawString(month, x - monthWidth/2, currentY);
    currentY += monthHeight + 5;

    tft->drawString(year, x - yearWidth/2, currentY);
    resetTextSettings();
}

// BMP drawing functions implementation
void helper_ui::drawBmp(const char *filename, int16_t x, int16_t y) {
    if ((x >= tft->width()) || (y >= tft->height())) return;

    fs::File bmpFS = SPIFFS.open(filename, "r");

    if (!bmpFS) {
        Serial.println("File not found");
        // Fallback: draw simple geometric logo
        tft->setTextColor(TFT_WHITE, TFT_BLACK);
        tft->setTextSize(1);
        tft->drawString("LOGO", x + 10, y + 10);
        return;
    }

    bmpDraw(bmpFS, x, y);
    bmpFS.close();
}

void helper_ui::bmpDraw(fs::File &bmpFile, int16_t x, int16_t y) {
    uint32_t seekOffset;
    uint16_t w, h, row, col;
    uint8_t r, g, b;
    uint32_t startTime = millis();

    if (read16(bmpFile) != 0x4D42) {
        Serial.println("File not a BMP");
        return;
    }

    read32(bmpFile);
    read32(bmpFile);
    seekOffset = read32(bmpFile);
    read32(bmpFile);
    w = read32(bmpFile);
    h = read32(bmpFile);

    if ((read16(bmpFile) != 1) || (read16(bmpFile) != 24) || (read32(bmpFile) != 0)) {
        Serial.println("BMP format not recognized.");
        return;
    }

    bool flip = true;
    if (h < 0) {
        h = -h;
        flip = false;
    }

    bmpFile.seek(seekOffset);

    uint16_t padding = (4 - ((w * 3) & 3)) & 3;
    uint8_t lineBuffer[w * 3 + padding];

    for (row = 0; row < h; row++) {
        bmpFile.read(lineBuffer, sizeof(lineBuffer));
        uint8_t* bptr = lineBuffer;
        
        for (col = 0; col < w; col++) {
            b = *bptr++;
            g = *bptr++;
            r = *bptr++;
            
            uint16_t color = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
            
            if (flip) {
                tft->drawPixel(x + col, y + (h - row - 1), color);
            } else {
                tft->drawPixel(x + col, y + row, color);
            }
        }
    }
    
    Serial.printf("BMP loaded in %lu ms\n", millis() - startTime);
}

uint16_t helper_ui::read16(fs::File &f) {
    uint16_t result;
    ((uint8_t *)&result)[0] = f.read();
    ((uint8_t *)&result)[1] = f.read();
    return result;
}

uint32_t helper_ui::read32(fs::File &f) {
    uint32_t result;
    ((uint8_t *)&result)[0] = f.read();
    ((uint8_t *)&result)[1] = f.read();
    ((uint8_t *)&result)[2] = f.read();
    ((uint8_t *)&result)[3] = f.read();
    return result;
}

void helper_ui::drawBmpCentered(const char *filename, int centerX, int centerY, int radius) {
    if (SPIFFS.begin(true)) {
        fs::File bmpFS = SPIFFS.open(filename, "r");
        
        if (!bmpFS) {
            Serial.println("BMP file not found: " + String(filename));
            drawCustomLogo(centerX, centerY, radius);
            return;
        }

        // Read BMP header to get dimensions
        if (read16(bmpFS) != 0x4D42) {
            Serial.println("Not a BMP file");
            bmpFS.close();
            drawCustomLogo(centerX, centerY, radius);
            return;
        }

        read32(bmpFS); // File size
        read32(bmpFS); // Reserved
        uint32_t offset = read32(bmpFS);
        read32(bmpFS); // Info header size
        int32_t bmpWidth = read32(bmpFS);
        int32_t bmpHeight = read32(bmpFS);

        // Validate BMP format
        if ((read16(bmpFS) != 1) || (read16(bmpFS) != 24) || (read32(bmpFS) != 0)) {
            Serial.println("Unsupported BMP format");
            bmpFS.close();
            drawCustomLogo(centerX, centerY, radius);
            return;
        }

        bmpFS.seek(offset);

        // Calculate scaling and positioning
        int drawWidth = bmpWidth;
        int drawHeight = bmpHeight;
        int drawX = centerX - bmpWidth / 2;
        int drawY = centerY - bmpHeight / 2;

        // If image is larger than circle, calculate visible area
        int startX = 0;
        int startY = 0;
        
        if (bmpWidth > radius * 2) {
            drawWidth = radius * 2;
            startX = (bmpWidth - drawWidth) / 2;
            drawX = centerX - radius;
        }
        
        if (bmpHeight > radius * 2) {
            drawHeight = radius * 2;
            startY = (bmpHeight - drawHeight) / 2;
            drawY = centerY - radius;
        }

        // Draw the BMP with cropping
        drawBmpCropped(bmpFS, drawX, drawY, drawWidth, drawHeight, bmpWidth, bmpHeight, startX, startY);
        bmpFS.close();
        
        Serial.printf("BMP drawn: %dx%d, visible: %dx%d\n", bmpWidth, bmpHeight, drawWidth, drawHeight);
    }
}

void helper_ui::drawBmpCropped(fs::File &bmpFile, int drawX, int drawY, int drawWidth, int drawHeight, 
                               int bmpWidth, int bmpHeight, int startX, int startY) {
    bool flip = true;
    if (bmpHeight < 0) {
        bmpHeight = -bmpHeight;
        flip = false;
    }

    // Calculate padding for original BMP
    uint16_t padding = (4 - ((bmpWidth * 3) & 3)) & 3;
    
    // Skip to the starting row
    bmpFile.seek(bmpFile.position() + (startY * (bmpWidth * 3 + padding)));

    // Buffer for one line of the original BMP
    uint8_t lineBuffer[bmpWidth * 3 + padding];

    for (int row = 0; row < drawHeight; row++) {
        if (startY + row >= bmpHeight) break;
        
        bmpFile.read(lineBuffer, sizeof(lineBuffer));
        uint8_t* bptr = lineBuffer + (startX * 3); // Start from startX
        
        for (int col = 0; col < drawWidth; col++) {
            if (startX + col >= bmpWidth) break;
            
            uint8_t b = *bptr++;
            uint8_t g = *bptr++;
            uint8_t r = *bptr++;
            
            uint16_t color = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
            
            // Calculate position with flipping
            int pixelX = drawX + col;
            int pixelY;
            if (flip) {
                pixelY = drawY + (drawHeight - row - 1);
            } else {
                pixelY = drawY + row;
            }
            
            // Only draw if within circle bounds (optional - for perfect circle crop)
            if (isPointInCircle(pixelX, pixelY, drawX + drawWidth/2, drawY + drawHeight/2, drawWidth/2)) {
                tft->drawPixel(pixelX, pixelY, color);
            } else {
                // For rectangular crop (faster), just draw everything
                tft->drawPixel(pixelX, pixelY, color);
            }
        }
        
        // If we're skipping rows at the end, break early
        if (startY + row + 1 >= bmpHeight) break;
    }
}

bool helper_ui::isPointInCircle(int x, int y, int centerX, int centerY, int radius) {
    int dx = x - centerX;
    int dy = y - centerY;
    return (dx * dx + dy * dy) <= (radius * radius);
}

// Fallback custom logo
void helper_ui::drawCustomLogo(int x, int y, int r) {
    // Draw a simple custom logo as fallback
    int logoSize = r * 0.7;
    
    // Draw centered square/rectangle
    tft->fillRect(x - logoSize/2, y - logoSize/2, logoSize, logoSize, TFT_NAVY);
    tft->drawRect(x - logoSize/2, y - logoSize/2, logoSize, logoSize, TFT_CYAN);
    
    // Draw center cross
    tft->drawLine(x - logoSize/4, y, x + logoSize/4, y, TFT_WHITE);
    tft->drawLine(x, y - logoSize/4, x, y + logoSize/4, TFT_WHITE);
    
    // Display "LOGO" text
    tft->setTextColor(TFT_WHITE, TFT_NAVY);
    tft->setTextSize(1);
    String text = "LOGO";
    int textWidth = tft->textWidth(text);
    int textHeight = tft->fontHeight();
    tft->drawString(text, x - textWidth/2, y - textHeight/2);
}