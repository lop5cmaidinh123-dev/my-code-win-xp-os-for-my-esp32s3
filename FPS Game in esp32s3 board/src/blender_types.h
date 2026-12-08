#pragma once

#include <stdint.h>

enum {
  BLENDER_MAX_OBJECTS = 4,
  BLENDER_MAX_VERTICES = 56
};

struct BlenderVec3 {
  float x;
  float y;
  float z;
};

struct BlenderObject {
  uint8_t shape;
  uint8_t material;
  float position[3];
  float rotation[3];
  float scale;
  BlenderVec3 vertexOffsets[BLENDER_MAX_VERTICES];
};

struct BlenderScene {
  uint32_t magic;
  uint8_t version;
  uint8_t objectCount;
  uint8_t selectedObject;
  uint8_t autoRotate;
  float cameraYaw;
  float cameraPitch;
  float cameraDistance;
  float lightYaw;
  float lightPitch;
  float lightIntensity;
  BlenderObject objects[BLENDER_MAX_OBJECTS];
};
