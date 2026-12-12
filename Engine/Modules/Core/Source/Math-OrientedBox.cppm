/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Math:OrientedBox;

import std;

import :Box;
import :Common;
import :Matrix;
import :Transformations;
import :Vector;

export namespace PonyEngine::Math
{
	/// @brief Oriented box.
	/// @tparam T Component type.
	/// @tparam Size Dimension.
	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	class OrientedBox final
	{
	public:
		using ValueType = T; ///< Component type.
		using CenterType = Vector<T, Size>; ///< Center type.
		using ExtentsType = Vector<T, Size>; ///< Extents type.
		using AxisType = Vector<T, Size>; ///< Axis type.

		static constexpr std::size_t Dimension = Size; ///< Dimension.
		static constexpr std::size_t CornerCount = Box<T, Size>::CornerCount; ///< Corner count.

		using CornersType = std::array<Vector<T, Size>, CornerCount>; ///< Corners type.

		/// @brief Creates a zero oriented box.
		[[nodiscard("Pure constructor")]]
		constexpr OrientedBox() noexcept;
		/// @brief Creates an oriented box with a zero center and default axes.
		/// @param halfExtents half-extents.
		[[nodiscard("Pure constructor")]]
		explicit constexpr OrientedBox(const Vector<T, Size>& halfExtents) noexcept;
		/// @brief Creates an oriented box with default axes.
		/// @param center Center.
		/// @param halfExtents half-extents.
		[[nodiscard("Pure constructor")]]
		constexpr OrientedBox(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents) noexcept;
		/// @brief Creates an oriented box.
		/// @param center Center.
		/// @param halfExtents Half-extents.
		/// @param axes Axes. Must be mutually perpendicular. They are normalized automatically with a fallback to a zero vector.
		[[nodiscard("Pure constructor")]]
		OrientedBox(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents, const Matrix<T, Size, Size>& axes) noexcept;
		[[nodiscard("Pure constructor")]]
		constexpr OrientedBox(const OrientedBox& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		constexpr OrientedBox(OrientedBox&& other) noexcept = default;

		constexpr ~OrientedBox() noexcept = default;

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
		/// @brief Gets the axes.
		/// @return Axes.
		[[nodiscard("Pure function")]]
		constexpr const Matrix<T, Size, Size>& Axes() const noexcept;
		/// @brief Sets the axes.
		/// @param axes Axes. Must be mutually perpendicular. They are normalized automatically with a fallback to a zero vector.
		void Axes(const Matrix<T, Size, Size>& axes) noexcept;
		/// @brief Gets the axis.
		/// @param index Axis index. Must be in range [0, Size).
		/// @return Axis.
		[[nodiscard("Pure function")]]
		constexpr const Vector<T, Size>& Axis(std::size_t index) const noexcept;
		/// @brief Sets the axis.
		/// @param index Axis index. Must be in range [0, Size).
		/// @param axis Axis. Must be perpendicular to other axes. It is normalized automatically with a fallback to a zero vector.
		void Axis(std::size_t index, const Vector<T, Size>& axis) noexcept;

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

		/// @brief Calculates a corner.
		/// @param index Corner index. Must be in range [0, CornerCount).
		/// @return Corner.
		[[nodiscard("Pure function")]]
		constexpr Vector<T, Size> Corner(std::size_t index) const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits);
		/// @brief Calculates corners.
		/// @return Corners.
		[[nodiscard("Pure function")]]
		constexpr CornersType Corners() const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits);

		/// @brief Normalizes the oriented box: normalizes the axes and modifies the half-extents.
		void Normalize() noexcept;
		/// @brief Gets a normalized oriented box: normalizes the axes and modifies the half-extents.
		/// @return Normalized oriented box.
		[[nodiscard("Pure function")]]
		OrientedBox Normalized() const noexcept;

		/// @brief Checks if all the data is finite.
		/// @return @a True if they are finite; @a false otherwise.
		[[nodiscard("Pure function")]]
		constexpr bool IsFinite() const noexcept;
		/// @brief Checks if all the axes are mutually perpendicular.
		/// @return @a True if they are mutually perpendicular; @a false otherwise.
		[[nodiscard("Pure function")]]
		constexpr bool AreAxesPerpendicular() const noexcept;
		/// @brief Checks if at least one axis is zero.
		/// @return @a True if at least one axis is zero; @a false otherwise.
		[[nodiscard("Pure function")]]
		constexpr bool HasZeroAxis() const noexcept;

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

		/// @brief Casts the oriented box to an oriented box of another type.
		/// @tparam U Target type.
		template<std::floating_point U> [[nodiscard("Pure operator")]]
		explicit constexpr operator OrientedBox<U, Size>() const noexcept;

		OrientedBox& operator =(const OrientedBox& other) noexcept = default;
		OrientedBox& operator =(OrientedBox&& other) noexcept = default;

		[[nodiscard("Pure operator")]]
		constexpr bool operator ==(const OrientedBox& other) const noexcept = default;

	private:
		Vector<T, Size> center; ///< Center.
		Vector<T, Size> halfExtents; ///< Half-extents.
		Matrix<T, Size, Size> axes; ///< Axes.
	};

	/// @brief Oriented rectangle.
	/// @tparam T Component type.
	template<std::floating_point T>
	using OrientedRect = OrientedBox<T, 2>;
	/// @brief Oriented cuboid.
	/// @tparam T Component type.
	template<std::floating_point T>
	using OrientedCuboid = OrientedBox<T, 3>;

	/// @brief Checks if the two oriented boxes are almost equal with the tolerance value.
	/// @tparam T Component type.
	/// @tparam Size Dimension.
	/// @param lhs Left box.
	/// @param rhs Right box.
	/// @param tolerance Tolerance.
	/// @return @a True if they are almost equal; @a false otherwise.
	template<std::floating_point T, std::size_t Size> [[nodiscard("Pure function")]]
	constexpr bool AreAlmostEqual(const OrientedBox<T, Size>& lhs, const OrientedBox<T, Size>& rhs, const Tolerance<T>& tolerance = Tolerance<T>()) noexcept;
}

namespace PonyEngine::Math
{
	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr OrientedBox<T, Size>::OrientedBox() noexcept :
		center(Vector<T, Size>::Zero()),
		halfExtents(Vector<T, Size>::Zero()),
		axes(Box<T, Size>::Axes)
	{
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr OrientedBox<T, Size>::OrientedBox(const Vector<T, Size>& halfExtents) noexcept :
		center(Vector<T, Size>::Zero()),
		halfExtents(Abs(halfExtents)),
		axes(Box<T, Size>::Axes)
	{
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr OrientedBox<T, Size>::OrientedBox(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents) noexcept :
		center(center),
		halfExtents(Abs(halfExtents)),
		axes(Box<T, Size>::Axes)
	{
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	OrientedBox<T, Size>::OrientedBox(const Vector<T, Size>& center, const Vector<T, Size>& halfExtents, const Matrix<T, Size, Size>& axes) noexcept :
		center(center),
		halfExtents(Abs(halfExtents)),
		axes(axes)
	{
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr const Vector<T, Size>& OrientedBox<T, Size>::Center() const noexcept
	{
		return center;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr void OrientedBox<T, Size>::Center(const Vector<T, Size>& center) noexcept
	{
		this->center = center;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr const Vector<T, Size>& OrientedBox<T, Size>::HalfExtents() const noexcept
	{
		return halfExtents;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr void OrientedBox<T, Size>::HalfExtents(const Vector<T, Size>& halfExtents) noexcept
	{
		this->halfExtents = Abs(halfExtents);
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr const T& OrientedBox<T, Size>::HalfExtent(const std::size_t index) const noexcept
	{
		return halfExtents[index];
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr void OrientedBox<T, Size>::HalfExtent(const std::size_t index, const T halfExtent) noexcept
	{
		halfExtents[index] = std::abs(halfExtent);
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr const Matrix<T, Size, Size>& OrientedBox<T, Size>::Axes() const noexcept
	{
		return axes;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	void OrientedBox<T, Size>::Axes(const Matrix<T, Size, Size>& axes) noexcept
	{
		this->axes = axes;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr const Vector<T, Size>& OrientedBox<T, Size>::Axis(const std::size_t index) const noexcept
	{
		return axes.Column(index);
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	void OrientedBox<T, Size>::Axis(const std::size_t index, const Vector<T, Size>& axis) noexcept
	{
		axes.Column(index, axis);
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr T OrientedBox<T, Size>::Extent(const std::size_t index) const noexcept
	{
		return halfExtents[index] * T{2};
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> OrientedBox<T, Size>::Extents() const noexcept
	{
		return halfExtents * T{2};
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr T OrientedBox<T, Size>::Surface() const noexcept
	{
		return Box<T, Size>(axes * halfExtents).Surface();
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr T OrientedBox<T, Size>::Volume() const noexcept
	{
		return Box<T, Size>(axes * halfExtents).Volume();
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> OrientedBox<T, Size>::Corner(std::size_t index) const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits)
	{
		Vector<T, Size> delta;
		for (std::size_t i = 0uz; i < Size; ++i, index >>= 1)
		{
			delta[i] = IsOdd(index) ? halfExtents[i] : -halfExtents[i];
		}

		return center + axes * delta;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr OrientedBox<T, Size>::CornersType OrientedBox<T, Size>::Corners() const noexcept requires (Size <= std::numeric_limits<std::size_t>::digits)
	{
		std::array<Vector<T, Size>, Size> scaledAxes;
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			scaledAxes[i] = axes.Column(i) * halfExtents[i];
		}

		std::array<Vector<T, Size>, CornerCount> corners;
		for (std::size_t i = 0uz; i < CornerCount; ++i)
		{
			corners[i] = center;
		}
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			const std::size_t step = 1uz << i;
			std::size_t j = 0uz;
			do
			{
				for (const std::size_t end = j + step; j < end; ++j)
				{
					corners[j] -= scaledAxes[i];
				}
				for (const std::size_t end = j + step; j < end; ++j)
				{
					corners[j] += scaledAxes[i];
				}
			} while (j < CornerCount);
		}

		return corners;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	void OrientedBox<T, Size>::Normalize() noexcept
	{
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			const Vector<T, Size>& axis = axes.Column(i);
			const T magnitude = axis.Magnitude();
			const bool isMagnitudeZero = AreAlmostEqual(magnitude, T{0});
			const T extentMultiplier = isMagnitudeZero ? T{0} : magnitude;
			const T axisMultiplier = isMagnitudeZero ? T{0} : T{1} / magnitude;

			halfExtents[i] *= magnitude;
			axes.Column(i, axis * axisMultiplier);
		}
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	OrientedBox<T, Size> OrientedBox<T, Size>::Normalized() const noexcept
	{
		OrientedBox box = *this;
		box.Normalize();
		return box;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr bool OrientedBox<T, Size>::IsFinite() const noexcept
	{
		return center.IsFinite() && halfExtents.IsFinite() && axes.IsFinite();
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr bool OrientedBox<T, Size>::AreAxesPerpendicular() const noexcept
	{
		return AreAlmostEqual(std::abs(axes.Determinant()), T{1});
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr bool OrientedBox<T, Size>::HasZeroAxis() const noexcept
	{
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			if (axes.Column(i).IsAlmostZero())
			{
				return true;
			}
		}

		return false;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr bool OrientedBox<T, Size>::Contains(const Vector<T, Size>& point) const noexcept
	{
		const Vector<T, Size> delta = point - center;
		for (std::size_t i = 0uz; i < Size; ++i)
		{
			if (std::abs(Dot(delta, axes.Column(i))) > halfExtents[i])
			{
				return false;
			}
		}

		return true;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	constexpr Vector<T, Size> OrientedBox<T, Size>::ClosestPoint(const Vector<T, Size>& point) const noexcept
	{
		const Vector<T, Size> delta = Clamp(TransformTranspose(axes, point - center), -halfExtents, halfExtents);
		return center + axes * delta;
	}

	template<std::floating_point T, std::size_t Size> requires (Size >= 1)
	template<std::floating_point U>
	constexpr OrientedBox<T, Size>::operator OrientedBox<U, Size>() const noexcept
	{
		return OrientedBox<U, Size>(static_cast<Vector<U, Size>>(center), static_cast<Vector<U, Size>>(halfExtents), static_cast<Matrix<U, Size, Size>>(axes));
	}

	template<std::floating_point T, std::size_t Size>
	constexpr bool AreAlmostEqual(const OrientedBox<T, Size>& lhs, const OrientedBox<T, Size>& rhs, const Tolerance<T>& tolerance) noexcept
	{
		return AreAlmostEqual(lhs.Center(), rhs.Center(), tolerance) && AreAlmostEqual(lhs.HalfExtents(), rhs.HalfExtents(), tolerance) &&
			AreAlmostEqual(lhs.Axes(), rhs.Axes(), tolerance);
	}
}
