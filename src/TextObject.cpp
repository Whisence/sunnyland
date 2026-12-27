#include <glad/glad.h>
#include "TextObject.h"

/*SymbolObject::SymbolObject(int charcode, float x, float y)
    : character(charcode)
{
        updateVertices();
        
}*/

inline std::u16string convertText(uint16_t t){
        std::u16string text;
        text.push_back(static_cast<char16_t>(t));
        return text;
}


SymbolObject::SymbolObject(std::uint16_t charcode, int x, int y, glm::vec4 color)
    : character(charcode), color(color)
{       
        if (character > 64 && character <= 96) {UpperCase = true; setPixelSize(64,64);}
        else {UpperCase = false; setPixelSize(64,48);}

        setPixelPos(x,y);
        
        //updateVertices();
        init();
        
}
void SymbolObject::Verticesinit(){
        int index = this->character;
        if (UpperCase) index-=64;
        if (index == 32) index = 63;
        
        else    if (!UpperCase) index-=70;
        
        
        if (index > Glyphs.size()) {//Случай выхода за массив букв
                verticesT[0] = {{pos.x, pos.y + size.y},                  {Glyphs[0].x0, Glyphs[0].y1}, color};   // левый верх
                verticesT[1] = {{pos.x, pos.y},                           {Glyphs[0].x0, Glyphs[0].y0}, color};   // левый низ
                verticesT[2] = {{pos.x + size.x / 2, pos.y},              {Glyphs[0].x1, Glyphs[0].y0}, color};   // правый низ
                verticesT[3] = {{pos.x + size.x / 2, pos.y + size.y},     {Glyphs[0].x1, Glyphs[0].y1}, color};   // правый верх
                return;
        }
        verticesT[0] = {{pos.x, pos.y + size.y},              {Glyphs[index].x0, Glyphs[index].y1}, {color.r, color.g, color.b, color.a}};   // левый верх
        verticesT[1] = {{pos.x, pos.y},                       {Glyphs[index].x0, Glyphs[index].y0}, {color.r, color.g, color.b, color.a}};   // левый низ
        verticesT[2] = {{pos.x + size.x / 2, pos.y},          {Glyphs[index].x1, Glyphs[index].y0}, {color.r, color.g, color.b, color.a}};   // правый низ
        verticesT[3] = {{pos.x + size.x / 2, pos.y + size.y}, {Glyphs[index].x1, Glyphs[index].y1}, {color.r, color.g, color.b, color.a}};   // правый верх
}
void SymbolObject::updateVertices(){
    Verticesinit();
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesT), verticesT, GL_DYNAMIC_DRAW);
}
void SymbolObject::init(){
    Verticesinit();
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesT), verticesT, GL_DYNAMIC_DRAW);

    // Атрибут 0: позиция (2 float)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(VertexRGBA), (void*)offsetof(VertexRGBA, pos));
    glEnableVertexAttribArray(0);
    // Атрибут 1: текстурные координаты (2 float)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(VertexRGBA), (void*)offsetof(VertexRGBA, tex));
    glEnableVertexAttribArray(1);
    // Атрибут 2: цвет текста (4 float)
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(VertexRGBA), (void*)offsetof(VertexRGBA, color));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    updateVertices();
}

TextObject::TextObject(std::u16string text, int x, int y, glm::vec4 color){
        for (int i = 0; i < text.size(); i++)
                this->symbols_list.push_back(SymbolObject(text[i], x+(36*i), y, {color.r,color.g,color.b,color.a}));
}
void TextObject::changeText(std::u16string text){
        for (int i = 0; i < text.size(); i++)
                if (i < symbols_list.size())
                        this->symbols_list[i].character = text[i];
                else
                        this->symbols_list.push_back(SymbolObject(text[i], symbols_list[i-1].xpos+(36), symbols_list[i-1].ypos, symbols_list[i-1].color));
        while (symbols_list.size() > text.size()) symbols_list.pop_back();
}       
void TextObject::draw(){ 
        for (int i = 0; i < symbols_list.size(); i++)
                symbols_list[i].draw();
}
void TextObject::setTexture(GLuint TexID){
        for (int i = 0; i < symbols_list.size(); i++)
                symbols_list[i].setTexture(TexID);
}