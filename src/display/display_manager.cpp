#include "display_manager.h"

const int display_manager::block_center[5][2] = {{110, 23}, {177, 120}, {110, 217}, {50, 80}, {50, 160}};
const int display_manager::block_radius[5] = {24, 64, 24, 35, 35};

display_manager::display_manager(): tft_helper(&tft){
    
}

bool display_manager::begin() {
    tft.begin();
    tft.setRotation(135);
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    return true;
}

void display_manager::block_1(String a){
    // tft.drawString(a, block_center[0][0], block_center[0][1]);
    // tft.drawCircle(block_center[0][0], block_center[0][1], block_radius[0],TFT_WHITE);
    tft_helper.show_logo(block_center[0][0], block_center[0][1], block_radius[0]);
}

void display_manager::block_2(String b){
    // tft.drawString(b, block_center[1][0], block_center[1][1]);
    // tft.drawCircle(block_center[1][0], block_center[1][1], block_radius[1],TFT_WHITE);
    String hour = b.substring(0,2);
    String minutes = b.substring(3, 5);
    String seconds = b.substring(6, 8);
    tft_helper.draw_clock(block_center[1][0], block_center[1][1], block_radius[1], hour.toInt(), minutes.toInt() ,seconds.toInt() );
}

void display_manager::block_3(String c){
    // tft.drawString(c, block_center[2][0], block_center[2][1]);
    // tft.drawCircle(block_center[2][0], block_center[2][1], block_radius[2],TFT_WHITE);
    tft_helper.show_gyro(block_center[2][0], block_center[2][1], block_radius[2], c.toInt());
}

void display_manager::block_4(String d){
    // tft.drawString(d, block_center[3][0], block_center[3][1]);
    // tft.drawCircle(block_center[3][0], block_center[3][1], block_radius[3],TFT_WHITE);
    tft_helper.show_temp(block_center[4][0], block_center[4][1], block_radius[3]);

}

void display_manager::block_5(String e){
    // tft.drawString(e, block_center[4][0], block_center[4][1]);
    // tft.drawCircle(block_center[4][0], block_center[4][1], block_radius[4],TFT_WHITE);
    tft_helper.show_date(block_center[3][0], block_center[3][1], block_radius[4]);
}

void display_manager::wake(){
    display_on = true;
}

void display_manager::sleep(){
    display_on = false;
}

void display_manager::clear(){
    tft.fillScreen(TFT_BLACK);
}