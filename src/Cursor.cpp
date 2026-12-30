#include "cursor.h"

void Cursor::mousePos(double mouseX, double mouseY, int winWidth, int winHeight) {
    //xpos = static_cast<float>((2.0f * mouseX) / winWidth - 1.0f);
    //ypos = static_cast<float>(1.0f - (2.0f * mouseY) / winHeight);
    xpos = static_cast<int>(mouseX - winWidth/2);
    ypos = static_cast<int>(winHeight/2 - mouseY);
}
