#include "render.h"



Renderer::Renderer(){
    //createShaders();
    //genBuffers();
}
Renderer::~Renderer(){
    //deleteShaders();

}

Renderer renderer;



void Renderer::genBuffers(){
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenVertexArrays(1,&txtVAO);
    glGenBuffers(1,&txtVBO);
}

void Renderer::fillBuffers(){
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex)*4*OM.amountOfObjects, nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex));
    glEnableVertexAttribArray(1);

    for (int ID = 0; ID < OM.amountOfObjects; ID++){
        float _xpos   = OM.objects[ID]->xpos * pixelX;
        float _ypos   = OM.objects[ID]->ypos * pixelY;
        float _width  = OM.objects[ID]->width* pixelX;
        float _height = OM.objects[ID]->height*pixelY;
        
        Vertex vertices[]{
            {{_xpos - _width/2, _ypos + _height/2}, {0.0f, 1.0f}},  // левый верх
            {{_xpos - _width/2, _ypos - _height/2}, {0.0f, 0.0f}},  // левый низ
            {{_xpos + _width/2, _ypos - _height/2}, {1.0f, 0.0f}},  // правый низ
            {{_xpos + _width/2, _ypos + _height/2}, {1.0f, 1.0f}}   // правый верх
        };
        glBufferSubData(GL_ARRAY_BUFFER, ID*sizeof(vertices), sizeof(vertices), vertices);
    }
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Renderer::render(){
    glBindVertexArray(VAO);
    int i = 0;
    for (auto& obj : OM.objects){
    glBindTexture(GL_TEXTURE_2D, obj->textureID);
    glDrawArrays(GL_TRIANGLE_FAN, i*4, 4);
    i++;
    }
    glBindVertexArray(0);
}
void Renderer::clearBuffers(){
    return;
}