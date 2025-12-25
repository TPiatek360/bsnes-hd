#include "hd-sprite.hpp"
#include <nall/string/markup/bml.hpp>
#include <nall/file.hpp>
#include <nall/location.hpp>
#include <nall/path.hpp>

auto HDSpritePack::load(string manifestPath) -> void {
  clear();
  if(!file::exists(manifestPath)) return;

  string manifestContent = string::read(manifestPath);
  auto document = BML::unserialize(manifestContent);

  for(auto spriteNode : document.find("sprite")) {
    HDSprite sprite;
    sprite.hash = spriteNode["hash"].natural();
    sprite.path = spriteNode["path"].text();
    sprite.scale = spriteNode["scale"].natural();
    if(sprite.scale == 0) sprite.scale = 1;
    sprite.transparentOriginal = spriteNode["transparent"].boolean();

    string imagePath = string{Location::dir(manifestPath), sprite.path};
    if(file::exists(imagePath)) {
      sprite.texture.load(imagePath);
      sprites.insert(sprite.hash, sprite);
    }
  }
  
  if(sprites.size() > 0) enabled = true;
}

auto HDSpritePack::find(uint64_t hash) -> HDSprite* {
  if(auto sprite = sprites.find(hash)) {
    return &sprite();
  }
  return nullptr;
}

auto HDSpritePack::clear() -> void {

  sprites.reset();

  enabled = false;

}



auto HDSpritePack::loadByHash(string romHash) -> void {
  string packPath = {Path::program(), "hd-packs/", romHash, "/manifest.bml"};
  load(packPath);
}

auto computeSpriteHash(uint16 tile, uint8 nameselect, uint8 palette, bool hflip, bool vflip, bool size, uint8 priority) -> uint64_t {



  Hash::CRC64 crc;



  crc.input(tile >> 0);



  crc.input(tile >> 8);



  crc.input(nameselect);



  crc.input(palette);





  crc.input(hflip);

  crc.input(vflip);

  crc.input(size);

  crc.input(priority);

  return crc.value();

}
