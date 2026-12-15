/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Math:Common;

import std;

import PonyEngine.Utility;

export namespace PonyEngine::Math
{
	/// @brief Tolerance.
	/// @tparam T Value type.
	template<std::floating_point T>
	struct Tolerance final
	{
		T relative = T{0.00001}; ///< Relative tolerance. Must be positive.
		T absolute = T{0.00000001}; ///< Absolute tolerance. Must be positive.

		/// @brief Casts the tolerance to a tolerance of another type.
		/// @tparam U Target type.
		template<std::floating_point U> [[nodiscard("Pure operator")]]
		explicit constexpr operator Tolerance<U>() const noexcept;
	};

	/// @brief Degrees to radians multiplier.
	/// @tparam T Value type.
	template<std::floating_point T>
	constexpr T DegToRad = std::numbers::pi_v<T> / T{180};
	/// @brief Radians to degrees multiplier.
	/// @tparam T Value type.
	template<std::floating_point T>
	constexpr T RadToDeg = T{180} / std::numbers::pi_v<T>;

	/// @brief Gets a floating point type based on the size of the integral type or the type itself if it's floating point.
	/// @tparam T Arithmetic type.
	template<Utility::Arithmetic T>
	using FloatingFor = std::conditional_t<std::is_floating_point_v<T>, T, 
		std::conditional_t<(sizeof(T) < sizeof(float)), float, 
		std::conditional_t<(sizeof(T) > sizeof(float)), long double, double>>>;

	/// @brief Checks if the two floating point values are almost equal with the tolerance value.
	/// @tparam T Floating point type.
	/// @param lhs First value.
	/// @param rhs Second value.
	/// @param tolerance Tolerance.
	/// @return @a True if the values are almost equal; @a false otherwise.
	template<std::floating_point T> [[nodiscard("Pure function")]]
	constexpr bool AreAlmostEqual(T lhs, T rhs, const Tolerance<T>& tolerance = Tolerance<T>{}) noexcept;

	/// @brief Sign function.
	/// @tparam T Value type.
	/// @param value Input.
	/// @return @a 1 if the @p value is positive or zero; @a -1 if the @p value is negative.
	template<Utility::Signed T> [[nodiscard("Pure function")]]
	constexpr T Sign(T value) noexcept;
	/// @brief Sign function that returns output as a value of another type.
	/// @tparam To Output type.
	/// @tparam From Value type.
	/// @param value Input.
	/// @return @a 1 if the @p value is positive or zero; @a -1 if the @p value is negative.
	template<Utility::Signed To, Utility::Signed From> [[nodiscard("Pure function")]]
	constexpr To Sign(From value) noexcept;
	/// @brief Sign function that transforms a @p bool to a value.
	/// @tparam T Output type.
	/// @param value Input.
	/// @return @a 1 if the @p value is @a true; @a -1 if the @p value is @a false.
	template<Utility::Signed T> [[nodiscard("Pure function")]]
	constexpr T Sign(bool value) noexcept;
	/// @brief Signum function.
	/// @tparam T Value type.
	/// @param value Input.
	/// @return @a 1 if the @p value is positive, @a -1 if the @p value is negative and 0 if the @p value is 0.
	template<Utility::Signed T> [[nodiscard("Pure function")]]
	constexpr T Signum(T value) noexcept;
	/// @brief Signum function that returns output as a value of another type.
	/// @tparam To Output type.
	/// @tparam From Input type.
	/// @param value Input.
	/// @return @a 1 if the @p value is positive, @a -1 if the @p value is negative and 0 if the @p value is 0.
	template<Utility::Signed To, Utility::Signed From> [[nodiscard("Pure function")]]
	constexpr To Signum(From value) noexcept;

	/// @brief Rounds the floating point value to an integral value and returns it as an integral value.
	/// @tparam From Input type.
	/// @tparam To Output type.
	/// @param from Input value.
	/// @return Rounded integral.
	template<std::unsigned_integral To, std::floating_point From> [[nodiscard("Pure function")]]
	constexpr To RoundToIntegral(From from) noexcept;
	/// @brief Rounds the floating point value to an integral value and returns it as an integral value.
	/// @tparam From Input type.
	/// @tparam To Output type.
	/// @param from Input value.
	/// @return Rounded integral.
	template<std::signed_integral To, std::floating_point From> [[nodiscard("Pure function")]]
	constexpr To RoundToIntegral(From from) noexcept;

	/// @brief Normalizes the value.
	/// @tparam Normalized Normalized floating point type.
	/// @tparam T Value type.
	/// @param value Value.
	/// @param min Minimum value. Must be less than or equal to the @p max.
	/// @param max Maximum value. Must be greater than or equal to the @p min.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic T> [[nodiscard("Pure function")]]
	constexpr Normalized Normalize(T value, T min, T max) noexcept;
	/// @brief Normalizes the value and clamps it to the range [0, 1].
	/// @tparam Normalized Normalized floating point type.
	/// @tparam T Value type.
	/// @param value Value.
	/// @param min Minimum value. Must be less than or equal to the @p max.
	/// @param max Maximum value. Must be greater than or equal to the @p min.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic T> [[nodiscard("Pure function")]]
	constexpr Normalized NormalizeClamped(T value, T min, T max) noexcept;
	/// @brief Normalizes the value and clamps it to the range [-1, 1].
	/// @tparam Normalized Normalized floating point type.
	/// @tparam T Value type.
	/// @param value Value.
	/// @param min Minimum value. Must be less than or equal to the @p max.
	/// @param max Maximum value. Must be greater than or equal to the @p min.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic T> [[nodiscard("Pure function")]]
	constexpr Normalized NormalizeClampedSigned(T value, T min, T max) noexcept;
	/// @brief Normalizes the value based on the origin and distance.
	/// @tparam Normalized Normalized floating point type.
	/// @tparam Value Value type.
	/// @tparam Distance Distance type.
	/// @param value Value.
	/// @param origin Origin value.
	/// @param distance Distance value. Must be greater than @a 0.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance> [[nodiscard("Pure function")]]
	constexpr Normalized NormalizeDistance(Value value, Value origin, Distance distance) noexcept;
	/// @brief Normalizes the value based on the origin and distance and clamps it to the range [0, 1].
	/// @tparam Normalized Normalized floating point type.
	/// @tparam Value Value type.
	/// @tparam Distance Distance type.
	/// @param value Value.
	/// @param origin Origin value.
	/// @param distance Distance value. Must be greater than @a 0.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance> [[nodiscard("Pure function")]]
	constexpr Normalized NormalizeDistanceClamped(Value value, Value origin, Distance distance) noexcept;
	/// @brief Normalizes the value based on the origin and distance and clamps it to the range [-1, 1].
	/// @tparam Normalized Normalized floating point type.
	/// @tparam Value Value type.
	/// @tparam Distance Distance type.
	/// @param value Value.
	/// @param origin Origin value.
	/// @param distance Distance value. Must be greater than @a 0.
	/// @return Normalized value.
	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance> [[nodiscard("Pure function")]]
	constexpr Normalized NormalizeDistanceClampedSigned(Value value, Value origin, Distance distance) noexcept;

	/// @brief Converts the normalized floating point value to a unorm value.
	/// @tparam To Target unorm type.
	/// @tparam ToBitOffset Bit offset in the target unorm type.
	/// @tparam ToBitCount Number of bits in the target unorm type.
	/// @tparam From Source floating point type.
	/// @param from Floating point value. Clamped to [0, 1] automatically.
	/// @return Unorm value.
	template<std::unsigned_integral To, std::size_t ToBitOffset = 0, std::size_t ToBitCount = std::numeric_limits<To>::digits, std::floating_point From> [[nodiscard("Pure function")]]
	constexpr To NormalizedToUnorm(From from) noexcept requires(ToBitCount > 0 && ToBitOffset + ToBitCount <= std::numeric_limits<To>::digits);
	/// @brief Converts the normalized floating point value to a snorm value.
	/// @tparam To Target snorm type.
	/// @tparam From Source floating point type.
	/// @param from Floating point value. Clamped to [-1, 1] automatically.
	/// @return Snorm value.
	/// @remark Snorm min value and snorm min value + 1 are treated the same.
	template<std::signed_integral To, std::floating_point From> [[nodiscard("Pure function")]]
	constexpr To NormalizedToSnorm(From from) noexcept;
	/// @brief Converts the unorm value to a unorm value of another type.
	/// @tparam To Target unorm type.
	/// @tparam ToBitOffset Bit offset in the target unorm type.
	/// @tparam ToBitCount Number of bits in the target unorm type.
	/// @tparam From Source unorm type.
	/// @tparam FromBitOffset Bit offset in the source unorm type.
	/// @tparam FromBitCount Number of bits in the source unorm type.
	/// @param from Unorm value.
	/// @return Unorm value.
	template<std::unsigned_integral To, std::size_t ToBitOffset = 0, std::size_t ToBitCount = std::numeric_limits<To>::digits, 
		std::unsigned_integral From, std::size_t FromBitOffset = 0, std::size_t FromBitCount = std::numeric_limits<From>::digits> [[nodiscard("Pure function")]]
	constexpr To UnormToUnorm(From from) noexcept requires(ToBitCount > 0 && ToBitOffset + ToBitCount <= std::numeric_limits<To>::digits && 
		FromBitCount > 0 && FromBitOffset + FromBitCount <= std::numeric_limits<From>::digits);
	/// @brief Converts the unorm value to a normalized floating point value.
	/// @tparam To Target floating point type.
	/// @tparam From Source unorm type.
	/// @tparam FromBitOffset Bit offset in the source unorm type.
	/// @tparam FromBitCount Number of bits in the source unorm type.
	/// @param from Unorm value.
	/// @return Floating point value.
	template<std::floating_point To, std::unsigned_integral From, std::size_t FromBitOffset = 0, std::size_t FromBitCount = std::numeric_limits<From>::digits> [[nodiscard("Pure function")]]
	constexpr To UnormToNormalized(From from) noexcept requires(FromBitCount > 0 && FromBitOffset + FromBitCount <= std::numeric_limits<From>::digits);
	/// @brief Converts the snorm value to a snorm value of another type.
	/// @tparam To Target snorm type.
	/// @tparam From Source snorm type.
	/// @param from Snorm value.
	/// @return Snorm value.
	/// @remark Snorm min value and snorm min value + 1 are treated the same.
	template<std::signed_integral To, std::signed_integral From> [[nodiscard("Pure function")]]
	constexpr To SnormToSnorm(From from) noexcept;
	/// @brief Converts the snorm value to a normalized floating point value.
	/// @tparam To Target floating point type.
	/// @tparam From Source snorm type.
	/// @param from Snorm value.
	/// @return Floating point value.
	/// @remark Snorm min value and snorm min value + 1 are treated the same.
	template<std::floating_point To, std::signed_integral From> [[nodiscard("Pure function")]]
	constexpr To SnormToNormalized(From from) noexcept;

	/// @brief Sums the values and clamps the result to the max value.
	/// @tparam T Value type.
	/// @param lhs Left value.
	/// @param rhs Right value.
	/// @return Sum.
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T SumClamp(T lhs, T rhs) noexcept;
	/// @brief Subtracts the @p rhs from the @p lhs and clamps the result to zero.
	/// @tparam T Value type.
	/// @param lhs Left value.
	/// @param rhs Right value.
	/// @return Difference.
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T DifferenceClamp(T lhs, T rhs) noexcept;

	/// @brief Divides the @p numerator by the @p denominator and ceils the result.
	/// @tparam T Value type.
	/// @param numerator Numerator.
	/// @param denominator Denominator. Must be greater than @a 0.
	/// @return Divided and ceiled value.
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T DivideCeil(T numerator, T denominator) noexcept;
	/// @brief Computes an aligned value.
	/// @tparam T Value type.
	/// @param value Input value.
	/// @param alignment Alignment. Must be a power of 2.
	/// @return Aligned value.
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T Align(T value, T alignment) noexcept;

	/// @brief Computes a factorial.
	/// @tparam T Value type.
	/// @param n Number of iterations.
	/// @return Factorial of @p n.
	template<std::unsigned_integral T>
	constexpr T Factorial(T n) noexcept;

	/// @brief Checks if the @p value is finite.
	/// @tparam T Value type.
	/// @param value Input.
	/// @return @a True if the value is finite; @a false otherwise.
	/// @remark It just calls @p std::isfinite(). It's made for simpler templates.
	template<Utility::Arithmetic T> [[nodiscard("Pure function")]]
	constexpr bool IsFinite(T value) noexcept;

	/// @brief Checks if the @p value is even.
	/// @tparam T Value type.
	/// @param value Input.
	/// @return @a True if the value is even; @a false otherwise.
	template<std::integral T> [[nodiscard("Pure function")]]
	constexpr bool IsEven(T value) noexcept;
	/// @brief Checks if the @p value is odd.
	/// @tparam T Value type.
	/// @param value Input.
	/// @return @a True if the value is odd; @a false otherwise.
	template<std::integral T> [[nodiscard("Pure function")]]
	constexpr bool IsOdd(T value) noexcept;
}

namespace PonyEngine::Math
{
	template<std::floating_point T>
	template<std::floating_point U>
	constexpr Tolerance<T>::operator Tolerance<U>() const noexcept
	{
		return Tolerance<U>{.relative = static_cast<U>(relative), .absolute = static_cast<U>(absolute)};
	}

	template<std::floating_point T>
	constexpr bool AreAlmostEqual(const T lhs, const T rhs, const Tolerance<T>& tolerance) noexcept
	{
		return std::abs(lhs - rhs) <= std::max(std::max(std::abs(lhs), std::abs(rhs)) * tolerance.relative, tolerance.absolute);
	}

	template<Utility::Signed T>
	constexpr T Sign(const T value) noexcept
	{
		return value < T{0} ? T{-1} : T{1};
	}

	template<Utility::Signed To, Utility::Signed From>
	constexpr To Sign(const From value) noexcept
	{
		return value < From{0} ? To{-1} : To{1};
	}

	template<Utility::Signed T>
	constexpr T Sign(const bool value) noexcept
	{
		return value ? T{1} : T{-1};
	}

	template<Utility::Signed T>
	constexpr T Signum(const T value) noexcept
	{
		return static_cast<T>((T{0} < value) - (value < T{0}));
	}

	template<Utility::Signed To, Utility::Signed From>
	constexpr To Signum(const From value) noexcept
	{
		return static_cast<To>((From{0} < value) - (value < From{0}));
	}

	template <std::unsigned_integral To, std::floating_point From>
	constexpr To RoundToIntegral(const From from) noexcept
	{
		return static_cast<To>(from + From{0.5});
	}

	template<std::signed_integral To, std::floating_point From>
	constexpr To RoundToIntegral(const From from) noexcept
	{
		return static_cast<To>(from + From{0.5} - (from < From{0}));
	}

	template<std::floating_point Normalized, Utility::Arithmetic T>
	constexpr Normalized Normalize(const T value, const T min, const T max) noexcept
	{
		using FloatingT = FloatingFor<T>;
		using Floating = std::conditional_t<sizeof(FloatingT) < sizeof(Normalized), Normalized, FloatingT>;

		const Floating valueFloat = static_cast<Floating>(value);
		const Floating minFloat = static_cast<Floating>(min);
		const Floating maxFloat = static_cast<Floating>(max);

		return static_cast<Normalized>((valueFloat - minFloat) / (maxFloat - minFloat));
	}

	template<std::floating_point Normalized, Utility::Arithmetic T>
	constexpr Normalized NormalizeClamped(const T value, const T min, const T max) noexcept
	{
		return std::clamp(Normalize<Normalized>(value, min, max), Normalized{0}, Normalized{1});
	}

	template<std::floating_point Normalized, Utility::Arithmetic T>
	constexpr Normalized NormalizeClampedSigned(const T value, const T min, const T max) noexcept
	{
		return std::clamp(Normalize<Normalized>(value, min, max), Normalized{-1}, Normalized{1});
	}

	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance>
	constexpr Normalized NormalizeDistance(const Value value, const Value origin, const Distance distance) noexcept
	{
		using FloatingValue = FloatingFor<Value>;
		using FloatingDistance = FloatingFor<Distance>;
		using FloatingT = std::conditional_t<sizeof(FloatingValue) < sizeof(FloatingDistance), FloatingDistance, FloatingValue>;
		using Floating = std::conditional_t<sizeof(FloatingT) < sizeof(Normalized), Normalized, FloatingT>;

		const Floating valueFloat = static_cast<Floating>(value);
		const Floating originFloat = static_cast<Floating>(origin);
		const Floating distanceFloat = static_cast<Floating>(distance);

		return static_cast<Normalized>((valueFloat - originFloat) / distanceFloat);
	}

	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance>
	constexpr Normalized NormalizeDistanceClamped(const Value value, const Value origin, const Distance distance) noexcept
	{
		return std::clamp(NormalizeDistance<Normalized>(value, origin, distance), Normalized{0}, Normalized{1});
	}

	template<std::floating_point Normalized, Utility::Arithmetic Value, Utility::Arithmetic Distance>
	constexpr Normalized NormalizeDistanceClampedSigned(const Value value, const Value origin, const Distance distance) noexcept
	{
		return std::clamp(NormalizeDistance<Normalized>(value, origin, distance), Normalized{-1}, Normalized{1});
	}

	template<std::unsigned_integral To, std::size_t ToBitOffset, std::size_t ToBitCount, std::floating_point From>
	constexpr To NormalizedToUnorm(const From from) noexcept requires (ToBitCount > 0 && ToBitOffset + ToBitCount <= std::numeric_limits<To>::digits)
	{
		using FloatingUnorm = FloatingFor<To>;
		using Floating = std::conditional_t<sizeof(FloatingUnorm) < sizeof(From), From, FloatingUnorm>;

		constexpr To maxValue = static_cast<To>(std::numeric_limits<To>::max() >> (std::numeric_limits<To>::digits - ToBitCount));
		constexpr Floating maxValueFloat = static_cast<Floating>(maxValue);

		const Floating value = static_cast<Floating>(std::clamp(from, From{0}, From{1}));
		return static_cast<To>(RoundToIntegral<To>(value * maxValueFloat) << ToBitOffset);
	}

	template<std::signed_integral To, std::floating_point From>
	constexpr To NormalizedToSnorm(const From from) noexcept
	{
		using FloatingSnorm = FloatingFor<To>;
		using Floating = std::conditional_t<sizeof(FloatingSnorm) < sizeof(From), From, FloatingSnorm>;

		constexpr To maxValue = std::numeric_limits<To>::max();
		constexpr Floating maxValueFloat = static_cast<Floating>(maxValue);

		const Floating value = static_cast<Floating>(std::clamp(from, From{-1}, From{1}));
		return RoundToIntegral<To>(value * maxValueFloat);
	}

	template<std::unsigned_integral To, std::size_t ToBitOffset, std::size_t ToBitCount, std::unsigned_integral From, std::size_t FromBitOffset, std::size_t FromBitCount>
	constexpr To UnormToUnorm(const From from) noexcept requires (ToBitCount > 0 && ToBitOffset + ToBitCount <= std::numeric_limits<To>::digits && 
		FromBitCount > 0 && FromBitOffset + FromBitCount <= std::numeric_limits<From>::digits)
	{
		if constexpr (ToBitCount == FromBitCount)
		{
			constexpr From maxValue = static_cast<From>(std::numeric_limits<From>::max() >> (std::numeric_limits<From>::digits - FromBitCount));
			const auto value = (from >> FromBitOffset) & maxValue;

			if constexpr (sizeof(To) > sizeof(value))
			{
				return static_cast<To>(value) << ToBitOffset;
			}
			else
			{
				return static_cast<To>(value << ToBitOffset);
			}
		}
		else
		{
			using FromFloating = FloatingFor<From>;
			using ToFloating = FloatingFor<To>;
			using Floating = std::conditional_t<sizeof(FromFloating) < sizeof(ToFloating), ToFloating, FromFloating>;

			return NormalizedToUnorm<To, ToBitOffset, ToBitCount, Floating>(UnormToNormalized<Floating, From, FromBitOffset, FromBitCount>(from));
		}
	}

	template<std::floating_point To, std::unsigned_integral From, std::size_t FromBitOffset, std::size_t FromBitCount>
	constexpr To UnormToNormalized(const From from) noexcept requires (FromBitCount > 0 && FromBitOffset + FromBitCount <= std::numeric_limits<From>::digits)
	{
		using FloatingUnorm = FloatingFor<From>;
		using Floating = std::conditional_t<sizeof(FloatingUnorm) < sizeof(To), To, FloatingUnorm>;

		constexpr From maxValue = static_cast<From>(std::numeric_limits<From>::max() >> (std::numeric_limits<From>::digits - FromBitCount));
		constexpr Floating maxValueFloat = static_cast<Floating>(maxValue);

		const To value = static_cast<To>(static_cast<Floating>((from >> FromBitOffset) & maxValue) / maxValueFloat);
		return std::clamp(value, To{0}, To{1});
	}

	template<std::signed_integral To, std::signed_integral From>
	constexpr To SnormToSnorm(const From from) noexcept
	{
		if constexpr (std::is_same_v<To, From>)
		{
			return from;
		}
		else
		{
			using FromFloating = FloatingFor<From>;
			using ToFloating = FloatingFor<To>;
			using Floating = std::conditional_t<sizeof(FromFloating) < sizeof(ToFloating), ToFloating, FromFloating>;

			return NormalizedToSnorm<To, Floating>(SnormToNormalized<Floating, From>(from));
		}
	}

	template<std::floating_point To, std::signed_integral From>
	constexpr To SnormToNormalized(const From from) noexcept
	{
		using FloatingSnorm = FloatingFor<From>;
		using Floating = std::conditional_t<sizeof(FloatingSnorm) < sizeof(To), To, FloatingSnorm>;

		constexpr From maxValue = std::numeric_limits<From>::max();
		constexpr Floating maxValueFloat = static_cast<Floating>(maxValue);

		const To value = static_cast<To>(static_cast<Floating>(from) / maxValueFloat);
		return std::clamp(value, To{-1}, To{1});
	}

	template<std::unsigned_integral T>
	constexpr T SumClamp(const T lhs, const T rhs) noexcept
	{
		const T result = lhs + rhs;
		return result < lhs ? std::numeric_limits<T>::max() : result;
	}

	template<std::unsigned_integral T>
	constexpr T DifferenceClamp(const T lhs, const T rhs) noexcept
	{
		return lhs < rhs ? T{0} : lhs - rhs;
	}

	template<std::unsigned_integral T>
	constexpr T DivideCeil(const T numerator, const T denominator) noexcept
	{
		return (numerator + denominator - T{1}) / denominator;
	}

	template<std::unsigned_integral T>
	constexpr T Align(const T value, const T alignment) noexcept
	{
		const T alignmentValue = alignment - T{1};
		return value + alignmentValue & ~alignmentValue;
	}

	template<std::unsigned_integral T>
	constexpr T Factorial(const T n) noexcept
	{
		T answer = T{1};
		for (T i = T{2}; i <= n; ++i)
		{
			answer *= i;
		}

		return answer;
	}

	template<Utility::Arithmetic T>
	constexpr bool IsFinite(const T value) noexcept
	{
		return std::isfinite(value);
	}

	template<std::integral T>
	constexpr bool IsEven(const T value) noexcept
	{
		return !IsOdd(value);
	}

	template<std::integral T>
	constexpr bool IsOdd(const T value) noexcept
	{
		return value & T{1};
	}
}
