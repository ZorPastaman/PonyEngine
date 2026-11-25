/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Body.h"

export module PonyEngine.Display:IDisplayObserver;

export namespace PonyEngine::Display
{
	/// @brief Display observer.
	class IDisplayObserver
	{
		PONY_INTERFACE_BODY(IDisplayObserver)

		/// @brief Invoked on display state change.
		/// @note It's always invoked on a main thread.
		virtual void OnDisplayChanged() {}
	};
}
