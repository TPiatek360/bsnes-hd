#pragma once
#include <nall/image.hpp>
#include <nall/hash/crc64.hpp>
#include <nall/string.hpp>
#include <nall/vector.hpp>

struct HDSprite {
  uint64_t hash;
  string path;
  uint scale = 1;
  bool transparentOriginal = false;
  image texture;
};

struct HDSpritePack {
  auto load(string manifestPath) -> void;
  auto loadByHash(string romHash) -> void;
  auto find(uint64_t hash) -> HDSprite*;
  auto clear() -> void;

  map<uint64_t, HDSprite> sprites;
  bool enabled = false;
};

auto computeSpriteHash(uint16 tile, uint8 nameselect, uint8 palette, bool hflip, bool vflip, bool size, uint8 priority) -> uint64_t;
