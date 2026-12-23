/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

export module PonyEngine.Text.WinAPI:Conversion;

import std;

export namespace PonyEngine::Text
{
	/// @brief Gets a size of a converted string.
	/// @param source Wide string.
	/// @return String size.
	[[nodiscard("Pure function")]]
	std::size_t GetStringSize(std::wstring_view source);
	/// @brief Gets a size of a converted string.
	/// @param source String.
	/// @return Wide string size.
	[[nodiscard("Pure function")]]
	std::size_t GetWideStringSize(std::string_view source);

	/// @brief Converts the wide string to the char array with UTF-8 encoding.
	/// @param source Source.
	/// @param target Converted string. Must be enough size.
	/// @return Actual target string size.
	std::size_t ConvertToString(std::wstring_view source, std::span<char> target);
	/// @brief Converts the UTF-8 string to the wide char array.
	/// @param source Source with UTF-8 encoding.
	/// @param target Converted string.
	/// @return Actual target string size.
	std::size_t ConvertToWideString(std::string_view source, std::span<wchar_t> target);

	/// @brief Converts the wide string to the char array with UTF-8 encoding.
	/// @param source Source.
	/// @param shrink Should it shrink the result string?
	/// @return Converted string.
	[[nodiscard("Pure function")]]
	std::string ConvertToString(std::wstring_view source, bool shrink = true);
	/// @brief Converts the UTF-8 string to the wide char array.
	/// @param source Source.
	/// @param shrink Should it shrink the result string?
	/// @return Converted string.
	[[nodiscard("Pure function")]]
	std::wstring ConvertToWideString(std::string_view source, bool shrink = true);
}

namespace PonyEngine::Text
{
	std::size_t GetStringSize(const std::wstring_view source)
	{
		if (source.empty()) [[unlikely]]
		{
			return 0uz;
		}

		const int length = WideCharToMultiByte(CP_UTF8, 0, source.data(), static_cast<int>(source.size()), nullptr, 0, nullptr, nullptr);
		if (length <= 0) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get UTF-8 string length: ErrorCode = '0x{:X}'", GetLastError()));
		}

		return static_cast<std::size_t>(length);
	}

	std::size_t GetWideStringSize(const std::string_view source)
	{
		if (source.empty()) [[unlikely]]
		{
			return 0uz;
		}

		const int length = MultiByteToWideChar(CP_UTF8, 0, source.data(), static_cast<int>(source.size()), nullptr, 0);
		if (length <= 0) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get wide string length: ErrorCode = '0x{:X}'", GetLastError()));
		}

		return static_cast<std::size_t>(length);
	}

	std::size_t ConvertToString(const std::wstring_view source, const std::span<char> target)
	{
		if (source.empty()) [[unlikely]]
		{
			return 0uz;
		}

		const int length = WideCharToMultiByte(CP_UTF8, 0, source.data(), static_cast<int>(source.size()), target.data(), static_cast<int>(target.size()), nullptr, nullptr);
		if (length <= 0) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to convert to UTF-8 string: ErrorCode = '0x{:X}'", GetLastError()));
		}

		return static_cast<std::size_t>(length);
	}

	std::size_t ConvertToWideString(const std::string_view source, const std::span<wchar_t> target)
	{
		if (source.empty()) [[unlikely]]
		{
			return 0uz;
		}

		const int length = MultiByteToWideChar(CP_UTF8, 0, source.data(), static_cast<int>(source.size()), target.data(), static_cast<int>(target.size()));
		if (length <= 0) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to convert to wide string: ErrorCode = '0x{:X}'", GetLastError()));
		}

		return static_cast<std::size_t>(length);
	}

	std::string ConvertToString(const std::wstring_view source, const bool shrink)
	{
		const std::size_t size = GetStringSize(source);
		auto string = std::string(size, '\0');
		const std::size_t actualSize = ConvertToString(source, string);
		string.resize(actualSize);

		if (shrink)
		{
			string.shrink_to_fit();
		}

		return string;
	}

	std::wstring ConvertToWideString(const std::string_view source, const bool shrink)
	{
		const std::size_t size = GetWideStringSize(source);
		auto string = std::wstring(size, L'\0');
		const std::size_t actualSize = ConvertToWideString(source, string);
		string.resize(actualSize);

		if (shrink)
		{
			string.shrink_to_fit();
		}

		return string;
	}
}
