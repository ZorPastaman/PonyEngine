/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureSize;

import std;

import PonyEngine.Math;

export namespace PonyEngine::RenderDevice
{
	using TextureSize = std::variant<Math::Vector1<std::uint32_t>, Math::Vector2<std::uint32_t>, Math::Vector3<std::uint32_t>>;
}
