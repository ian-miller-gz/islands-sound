// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::DRESS::COLOUR {

struct Triple {
  Float a = 0.0f, b = 0.0f, c = 0.0f;
};
struct Matrix {
  Triple a, b, c;
};

constexpr Matrix CONES = {
  {0.4122214708f, 0.5363325363f, 0.0514459929f},
  {0.2119034982f, 0.6806995451f, 0.1073969566f},
  {0.0883024619f, 0.2817188376f, 0.6299787005f}};
constexpr Matrix LAB = {
  {0.2104542553f, 0.7936177850f, -0.0040720468f},
  {1.9779984951f, -2.4285922050f, 0.4505937099f},
  {0.0259040371f, 0.7827717662f, -0.8086757660f}};
constexpr Matrix UNLAB = {
  {1.0f, 0.3963377774f, 0.2158037573f},
  {1.0f, -0.1055613458f, -0.0638541728f},
  {1.0f, -0.0894841775f, -1.2914855480f}};
constexpr Matrix UNCONES = {
  {4.0767416621f, -3.3077115913f, 0.2309699292f},
  {-1.2684380046f, 2.6097574011f, -0.3413193965f},
  {-0.0041960863f, -0.7034186147f, 1.7076147010f}};

constexpr Triple WEIGHTS = {0.2126f, 0.7152f, 0.0722f};

constexpr auto dot(const Triple &one, const Triple &two) -> Float {
  return one.a * two.a + one.b * two.b + one.c * two.c;
}

constexpr auto cross(const Matrix &matrix, const Triple &one) -> Triple {
  return {dot(matrix.a, one), dot(matrix.b, one), dot(matrix.c, one)};
}

}  // namespace SOUND::DRESS::COLOUR
