#ifndef TEXT
#define TEXT
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include "GameObject.h"
#include <array>
#include <string>
#include <vector>
class SymbolObject : public GameObject{
    public:
        glm::vec4 color;
        bool UpperCase;
        uint16_t character;
        //SymbolObject(int charcode, float x, float y); //Конструктор
        SymbolObject (std::uint16_t charcode, float x, float y, glm::vec4 color); //новый конструктор
        ~SymbolObject() = default;//Деструктор
        void Verticesinit() override;
        void init() override;
        void updateVertices() override;
        VertexRGBA verticesT[4];
};
class TextObject{
    public:
        TextObject(std::u16string text, float x, float y, glm::vec4 color);
        ~TextObject() = default; //деструктор
        std::vector<SymbolObject> symbols_list;
        void draw();
        void setTexture(GLuint TexID);
};
struct GlyphUV {//Структура для хранения текстурных координат одного символа
    float x0, y0, x1, y1;
};

inline const std::array<GlyphUV, 87> Glyphs = {{
    
    {  1.f/64.f, 13.f/64.f,  8.f/64.f, 23.f/64.f},//неизвестный символ
    {  1.f/64.f, 58.f/64.f,  5.f/64.f, 63.f/64.f},//A
    {  7.f/64.f, 58.f/64.f, 11.f/64.f, 63.f/64.f},//B
    { 13.f/64.f, 58.f/64.f, 17.f/64.f, 63.f/64.f},//C
    { 19.f/64.f, 58.f/64.f, 23.f/64.f, 63.f/64.f},//D
    { 25.f/64.f, 58.f/64.f, 29.f/64.f, 63.f/64.f},//E
    {  1.f/64.f, 51.f/64.f,  5.f/64.f, 56.f/64.f},//F
    {  7.f/64.f, 51.f/64.f, 11.f/64.f, 56.f/64.f},//G
    { 13.f/64.f, 51.f/64.f, 17.f/64.f, 56.f/64.f},//H
    { 19.f/64.f, 51.f/64.f, 22.f/64.f, 56.f/64.f},//I
    { 24.f/64.f, 51.f/64.f, 27.f/64.f, 56.f/64.f},//J
    { 28.f/64.f, 51.f/64.f, 32.f/64.f, 56.f/64.f},//K
    {  1.f/64.f, 44.f/64.f,  5.f/64.f, 49.f/64.f},//L
    {  7.f/64.f, 44.f/64.f, 12.f/64.f, 49.f/64.f},//M
    { 13.f/64.f, 44.f/64.f, 17.f/64.f, 49.f/64.f},//N
    { 19.f/64.f, 44.f/64.f, 23.f/64.f, 49.f/64.f},//O
    { 25.f/64.f, 44.f/64.f, 29.f/64.f, 49.f/64.f},//P
    {  1.f/64.f, 38.f/64.f,  6.f/64.f, 43.f/64.f},//Q
    {  7.f/64.f, 38.f/64.f, 11.f/64.f, 43.f/64.f},//R
    { 13.f/64.f, 38.f/64.f, 17.f/64.f, 43.f/64.f},//S
    { 18.f/64.f, 38.f/64.f, 23.f/64.f, 43.f/64.f},//T
    { 24.f/64.f, 38.f/64.f, 28.f/64.f, 43.f/64.f},//U
    {  1.f/64.f, 32.f/64.f,  6.f/64.f, 37.f/64.f},//V
    {  7.f/64.f, 32.f/64.f, 12.f/64.f, 37.f/64.f},//W
    { 13.f/64.f, 32.f/64.f, 18.f/64.f, 37.f/64.f},//X
    { 19.f/64.f, 32.f/64.f, 24.f/64.f, 37.f/64.f},//Y
    { 26.f/64.f, 32.f/64.f, 31.f/64.f, 37.f/64.f},//Z///
    { 33.f/64.f, 58.f/64.f, 37.f/64.f, 63.f/64.f},//a
    { 39.f/64.f, 58.f/64.f, 43.f/64.f, 64.f/64.f},//b
    { 45.f/64.f, 58.f/64.f, 49.f/64.f, 63.f/64.f},//c
    { 51.f/64.f, 58.f/64.f, 55.f/64.f, 64.f/64.f},//d
    { 57.f/64.f, 58.f/64.f, 61.f/64.f, 63.f/64.f},//e
    { 33.f/64.f, 51.f/64.f, 37.f/64.f, 57.f/64.f},//f
    { 38.f/64.f, 50.f/64.f, 42.f/64.f, 56.f/64.f},//g
    { 44.f/64.f, 51.f/64.f, 48.f/64.f, 57.f/64.f},//h
    { 49.f/64.f, 51.f/64.f, 52.f/64.f, 56.f/64.f},//i
    { 53.f/64.f, 51.f/64.f, 56.f/64.f, 56.f/64.f},//j
    { 57.f/64.f, 51.f/64.f, 61.f/64.f, 57.f/64.f},//k
    { 33.f/64.f, 44.f/64.f, 36.f/64.f, 50.f/64.f},//l
    { 38.f/64.f, 44.f/64.f, 43.f/64.f, 49.f/64.f},//m
    { 45.f/64.f, 44.f/64.f, 49.f/64.f, 49.f/64.f},//n
    { 51.f/64.f, 44.f/64.f, 55.f/64.f, 49.f/64.f},//o
    { 57.f/64.f, 43.f/64.f, 61.f/64.f, 49.f/64.f},//p
    { 33.f/64.f, 37.f/64.f, 37.f/64.f, 43.f/64.f},//q
    { 39.f/64.f, 38.f/64.f, 43.f/64.f, 43.f/64.f},//r
    { 45.f/64.f, 38.f/64.f, 48.f/64.f, 43.f/64.f},//s
    { 50.f/64.f, 38.f/64.f, 53.f/64.f, 43.f/64.f},//t
    { 55.f/64.f, 38.f/64.f, 59.f/64.f, 43.f/64.f},//u
    { 60.f/64.f, 38.f/64.f, 63.f/64.f, 43.f/64.f},//v
    { 33.f/64.f, 32.f/64.f, 38.f/64.f, 37.f/64.f},//w
    { 40.f/64.f, 32.f/64.f, 43.f/64.f, 37.f/64.f},//x
    { 45.f/64.f, 32.f/64.f, 49.f/64.f, 37.f/64.f},//y
    { 51.f/64.f, 32.f/64.f, 55.f/64.f, 37.f/64.f},//z
    {  2.f/64.f, 25.f/64.f,  6.f/64.f, 30.f/64.f},//0
    {  8.f/64.f, 25.f/64.f, 11.f/64.f, 30.f/64.f},//1
    { 13.f/64.f, 25.f/64.f, 17.f/64.f, 30.f/64.f},//2
    { 19.f/64.f, 25.f/64.f, 23.f/64.f, 30.f/64.f},//3
    { 25.f/64.f, 25.f/64.f, 29.f/64.f, 30.f/64.f},//4
    { 31.f/64.f, 25.f/64.f, 35.f/64.f, 30.f/64.f},//5
    { 37.f/64.f, 25.f/64.f, 41.f/64.f, 30.f/64.f},//6
    { 43.f/64.f, 25.f/64.f, 47.f/64.f, 30.f/64.f},//7
    { 49.f/64.f, 25.f/64.f, 53.f/64.f, 30.f/64.f},//8
    { 55.f/64.f, 25.f/64.f, 59.f/64.f, 30.f/64.f},//9
    { 58.f/64.f, 32.f/64.f, 62.f/64.f, 36.f/64.f},//space 
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
    {},//
}};
#endif