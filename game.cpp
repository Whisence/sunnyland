#include "src/game.h"
#include "src/GameObject.h"
#include "src/Cursor.h"
#include "src/ObjectManager.h"
#include <vector>
#include "src/AssetsManager.h"
#include "src/TextureLoader.h"

Game game;
void gameInit(){
    textureList();
    
    std::vector <GameObject*> tiles;
    for (int i=0; i<64; i++){
        GameObject* Tile = new GameObject(i%8*64, i/8*64, 64, 64);
        Tile->setTexture(getTexture("Grass"));
        tiles.push_back(std::move(Tile));
        //std::cout << Tile;
    }
    Cursor* cursor = new Cursor;
    cursor->setPixelSize(256, 256);
    cursor->setTexture(getTexture("Cursor"));
}
void gameUpdate(){
    return;
}


void textureList(){
    addTexture("Grass", loadTexture(asset("grass1.png")));
    addTexture("Cursor",loadTexture(asset("cursor.png")));
    addTexture("Font",  loadTexture(asset("font3.png")));
    addTexture("Tile",  loadTexture(asset("tile.png")));
}