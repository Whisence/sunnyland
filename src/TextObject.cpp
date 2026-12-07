#include "TextObject.h"

/*SymbolObject::SymbolObject(int charcode, float x, float y)
    : character(charcode)
{
        updateVertices();
        
}*/
SymbolObject::SymbolObject(std::uint16_t charcode, float x, float y)
    : character(charcode)
{       
        if (character > 64 && character <= 96) UpperCase = true; else UpperCase = false;
        setPosition(x,y);
        updateVertices();
        
}
void SymbolObject::Verticesinit(){
        int index = this->character;
        if (UpperCase) index-=64;
        if (!UpperCase) index-=96;
        
        if (index > Glyphs.size()) {//Случай выхода за массив букв
                vertices[0] = {{pos.x, pos.y + size.y},                  {Glyphs[0].x0, Glyphs[0].y1}};   // левый верх
                vertices[1] = {{pos.x, pos.y},                           {Glyphs[0].x0, Glyphs[0].y0}};   // левый низ
                vertices[2] = {{pos.x + size.x / 2, pos.y},              {Glyphs[0].x1, Glyphs[0].y0}};   // правый низ
                vertices[3] = {{pos.x + size.x / 2, pos.y + size.y / 2}, {Glyphs[0].x1, Glyphs[0].y1}};   // правый верх
                return;
        }
        vertices[0] = {{pos.x, pos.y + size.y},              {Glyphs[index].x0, Glyphs[index].y1}};   // левый верх
        vertices[1] = {{pos.x, pos.y},                       {Glyphs[index].x0, Glyphs[index].y0}};   // левый низ
        vertices[2] = {{pos.x + size.x / 2, pos.y},          {Glyphs[index].x1, Glyphs[index].y0}};   // правый низ
        vertices[3] = {{pos.x + size.x / 2, pos.y + size.y}, {Glyphs[index].x1, Glyphs[index].y1}};   // правый верх
}

TextObject::TextObject(std::u16string text, float x, float y){
        for (int i = 0; i < text.size(); i++)

                this->symbols_list.push_back(SymbolObject(text[i], x+(0.07f*i), y));
}
void TextObject::draw(){
        for (int i = 0; i < symbols_list.size(); i++)
                symbols_list[i].draw();
}
void TextObject::setTexture(GLuint TexID){
        for (int i = 0; i < symbols_list.size(); i++)
                symbols_list[i].setTexture(TexID);
}