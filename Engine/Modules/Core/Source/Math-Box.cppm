/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Math:Box;

import std;

import PonyEngine.Utility;

import :Common;
import :Matrix;
import :Vector;

export namespace PonyEngine::Math
{
	/// @brief Box.
	/// @tparam T Component type.
	/// @tparam Size Dimension.
	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	class Box final
	{
	private:
		/// @brief Calculates corner count.
		/// @return Corner count.
		[[nodiscard("Pure function")]]
		static constexpr std::size_t CalculateCornerCount() noexcept;

	public:
		using ValueType = T; ///< Component type.
		using CenterType = Vector<T, Size>; ///< Center type.
		using ExtentsType = Vector<T, Size>; ///< Extents type.

		static constexpr std::size_t Dimension = Size; ///< Dimension.
		static constexpr Matrix<T, Size, Size> Axes = Matrix<T, Size, Size>::Identity(); ///< Axes.
		static constexpr std::size_t CornerCount = CalculateCornerCount(); ///< Corner count.

		using CornersType = std::array<Vector<T, Size>, CornerCount>; ///< Corners type.

		/// @brief Creates a zero box.
		[[nodiscard("Pure constructor")]]
		constexpr Box() noexcept = default;
		/// @brief Creates a box with a zero center.
		/// @param halfExtents Half-extents.
		[[nodiscard("Pure constructor")]]
		explicit constexpr Box(const Vector<T, Size>& halfExtents) noexcept;
		/// @brief Creates a box.
		/// @param center Center.
		/// @param halfExtents Half-extents.
		[[nodiscard("Pure constructor")]]
		constexpr Box(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents) noexcept;
		[[nodiscard("Pure constructor")]]
		constexpr Box(const Box& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		constexpr Box(Box&& other) noexcept = default;

		constexpr ~Box() noexcept = default;

		/// @brief Gets the center.
		/// @return Center.
		[[nodiscard("Pure function")]]
		constexpr const Vector<T, Size>& Center() const noexcept;
		/// @brief Sets the center.
		/// @param center Center.
		constexpr void Center(const Vector<T, Size>& center) noexcept;
		/// @brief Gets the half-extents.
		/// @return Half-extents.
		[[nodiscard("Pure function")]]
		constexpr const Vector<T, Size>& HalfExtents() const noexcept;
		/// @brief Sets the half-extents.
		/// @param halfExtents Half-extents.
		constexpr void HalfExtents(const Vector<T, Size>& halfExtents) noexcept;
		/// @brief Gets the half-extent.
		/// @param index Half-extent index. Must be in range [0, Size).
		/// @return Half-extent.
		[[nodiscard("Pure function")]]
		constexpr const T& HalfExtent(std::size_t index) const noexcept;
		/// @brief Sets the half-extent.
		/// @param index Half-extent index. Must be in range [0, Size).
		/// @param halfExtent Half-extent.
		constexpr void HalfExtent(std::size_t index, T halfExtent) noexcept;

		/// @brief Calculates the width.
		/// @return Width.
		[[nodiscard("Pure function")]]
		constexpr T Width() const noexcept;
		/// @brief Calculates the height.
		/// @return Height.
		[[nodiscard("Pure function")]]
		constexpr T Height() const noexcept requires (Size >= 2);
		/// @brief Calculates the depth.
		/// @return Depth.
		[[nodiscard("Pure function")]]
		constexpr T Depth() const noexcept requires (Size >= 3);
		/// @brief Calculates the extent.
		/// @param index Extent index. Must be in range [0, Size).
		/// @return Extent.
		[[nodiscard("Pure function")]]
		constexpr T Extent(std::size_t index) const noexcept;
		/// @brief Calculates the extents.
		/// @return Extents.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> Extents() const noexcept;
		/// @brief Calculates a surface area.
		/// @return Surface area.
		[[nodiscard("Pure function")]]
		constexpr T Surface() const noexcept;
		/// @brief Calculates a volume.
		/// @return Volume.
		[[nodiscard("Pure function")]]
		constexpr T Volume() const noexcept;

		/// @brief Calculates a minimal value on an axis.
		/// @param index Axis index. Must be in range [0, Size).
		/// @return Minimal value.
		[[nodiscard("Pure function")]]
		constexpr T Min(std::size_t index) const noexcept;
		/// @brief Calculates a minimal point.
		/// @return Minimal point.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> Min() const noexcept;
		/// @brief Calculates a maximal value on an axis.
		/// @param index Axis index. Must be in range [0, Size).
		/// @return Maximal value.
		[[nodiscard("Pure function")]]
		constexpr T Max(std::size_t index) const noexcept;
		/// @brief Calculates a maximal point.
		/// @return Maximal point.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> Max() const noexcept;
		/// @brief Calculates a corner.
		/// @param index Corner index. Must be in range [0, CornerCount).
		/// @return Corner.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> Corner(std::size_t index) const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits);
		/// @brief Calculates corners.
		/// @return Corners.
		[[nodiscard("Pure function")]]
		constexpr CornersType Corners() const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits);

		/// @brief Checks if all the data is finite.
		/// @return @a True if they are finite; @a false otherwise.
		[[nodiscard("Pure function")]]
		constexpr bool IsFinite() const noexcept requires (std::is_floating_point_v<T>);

		/// @brief Checks if the box contains the @p point.
		/// @param point Point to check.
		/// @return @a True if it contains; @a false otherwise.
		[[nodiscard("Pure function")]]
		constexpr bool Contains(const Vector<T, Size>& point) const noexcept;
		/// @brief Calculates the closest point on the box.
		/// @param point Point.
		/// @return The closest point. If the @p point lies inside the box, the @p point is returned.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> ClosestPoint(const Vector<T, Size>& point) const noexcept;

		/// @brief Casts the box to a box of another type.
		/// @tparam U Target type.
		template<Utility::Arithmetic U> [[nodiscard("Pure operator")]]
		explicit constexpr operator Box<U, Size>() const noexcept;

		constexpr Box& operator =(const Box& other) noexcept = default;
		constexpr Box& operator =(Box&& other) noexcept = default;

		[[nodiscard("Pure operator")]]
		constexpr bool operator ==(const Box& other) const noexcept = default;

	private:
		Vector<T, Size> center; ///< Center.
		Vector<T, Size> halfExtents; ///< Half-extents.
	};

	/// @brief Rectangle.
	/// @tparam T Component type.
	template<Utility::Arithmetic T>
	using Rect = Box<T, 2>;
	/// @brief Cuboid.
	/// @tparam T Component type.
	template<Utility::Arithmetic T>
	using Cuboid = Box<T, 3>;

	/// @brief Checks if the two boxes are almost equal with the tolerance value.
	/// @tparam T Component type.
	/// @tparam Size Dimension.
	/// @param lhs Left box.
	/// @param rhs Right box.
	/// @param tolerance Tolerance.
	/// @return @a True if they are almost equal; @a false otherwise.
	template<std::floating_point T, std::size_t Size> [[nodiscard("Pure function")]]
	constexpr bool AreAlmostEqual(const Box<T, Size>& lhs, const Box<T, Size>& rhs, const Tolerance<T>& tolerance = Tolerance<T>()) noexcept;
}

namespace PonyEngine::Math
{
	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr std::size_t Box<T, Size>::CalculateCornerCount() noexcept
	{
		std::size_t cornerCount = 2uz;
		for (std::size_t i = 1uz; i < Size; ++i)
		{
			cornerCount *= 2uz;
		}

		return cornerCount;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Box<T, Size>::Box(const Vector<T, Size>& halfExtents) noexcept :
		center(Vector<T, Size>::Zero()),
		halfExtents(Abs(halfExtents))
	{
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Box<T, Size>::Box(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents) noexcept :
		center(center),
		halfExtents(Abs(halfExtents))
	{
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr const Vector<T, Size>& Box<T, Size>::Center() const noexcept
	{
		return center;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr void Box<T, Size>::Center(const Vector<T, Size>& center) noexcept
	{
		this->center = center;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr const Vector<T, Size>& Box<T, Size>::HalfExtents() const noexcept
	{
		return halfExtents;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr void Box<T, Size>::HalfExtents(const Vector<T, Size>& halfExtents) noexcept
	{
		this->halfExtents = Abs(halfExtents);
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr const T& Box<T, Size>::HalfExtent(const std::size_t index) const noexcept
	{
		return halfExtents[index];
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr void Box<T, Size>::HalfExtent(const std::size_t index, const T halfExtent) noexcept
	{
		halfExtents[index] = std::abs(halfExtent);
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Width() const noexcept
	{
		return Extent(0uz);
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Height() const noexcept requires (Size >= 2)
	{
		return Extent(1uz);
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Depth() const noexcept requires (Size >= 3)
	{
		return Extent(2uz);
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Extent(const std::size_t index) const noexcept
	{
		return halfExtents[index] * T{2};
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> Box<T, Size>::Extents() const noexcept
	{
		return halfExtents * T{2};
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Surface() const noexcept
	{
		T answer = T{0};
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			T product = T{1};
			for (std::size_t j = 0uz; j < i; ++j)
			{
				product *= Extent(j);
			}
			for (std::size_t j = i + 1uz; j < Size; ++j)
			{
				product *= Extent(j);
			}
			answer += product;
		}

		return answer * T{2};
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Volume() const noexcept
	{
		T answer = T{1};
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			answer *= Extent(i);
		}

		return answer;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Min(const std::size_t index) const noexcept
	{
		return center[index] - halfExtents[index];
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> Box<T, Size>::Min() const noexcept
	{
		Vector<T, Size> answer;
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			answer[i] = Min(i);
		}

		return answer;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr T Box<T, Size>::Max(const std::size_t index) const noexcept
	{
		return center[index] + halfExtents[index];
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> Box<T, Size>::Max() const noexcept
	{
		Vector<T, Size> answer;
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			answer[i] = Max(i);
		}

		return answer;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> Box<T, Size>::Corner(std::size_t index) const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits)
	{
		Vector<T, Size> corner;
		for (std::size_t i = 0uz; i < Size; ++i, index >>= 1uz)
		{
			corner[i] = index & 1uz ? Max(i) : Min(i);
		}

		return corner;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Box<T, Size>::CornersType Box<T, Size>::Corners() const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits)
	{
		const Vector<T, Size> min = Min();
		const Vector<T, Size> max = Max();

		std::array<Vector<T, Size>, CornerCount> corners;
		for (std::size_t i = 0uz; i < CornerCount; ++i)
		{
			Vector<T, Size>& corner = corners[i];
			for (std::size_t j = 0uz, index = i; j < Size; ++j, index >>= 1uz)
			{
				corner[j] = index & 1uz ? max[j] : min[j];
			}
		}

		return corners;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr bool Box<T, Size>::IsFinite() const noexcept requires (std::is_floating_point_v<T>)
	{
		return center.IsFinite() && halfExtents.IsFinite();
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr bool Box<T, Size>::Contains(const Vector<T, Size>& point) const noexcept
	{
		for (std::size_t i = 0; i < Size; ++i)
		{
			if (std::abs(point[i] - center[i]) > halfExtents[i])
			{
				return false;
			}
		}

		return true;
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> Box<T, Size>::ClosestPoint(const Vector<T, Size>& point) const noexcept
	{
		return Clamp(point, Min(), Max());
	}

	template<Utility::Arithmetic T, std::size_t Size> requires (Size >= 1)
	template<Utility::Arithmetic U>
	constexpr Box<T, Size>::operator Box<U, Size>() const noexcept
	{
		return Box<U, Size>(static_cast<Vector<U, Size>>(center), static_cast<Vector<U, Size>>(halfExtents));
	}

	template<std::floating_point T, std::size_t Size>
	constexpr bool AreAlmostEqual(const Box<T, Size>& lhs, const Box<T, Size>& rhs, const Tolerance<T>& tolerance) noexcept
	{
		return AreAlmostEqual(lhs.Center(), rhs.Center(), tolerance) && AreAlmostEqual(lhs.HalfExtents(), rhs.HalfExtents(), tolerance);
	}
}
