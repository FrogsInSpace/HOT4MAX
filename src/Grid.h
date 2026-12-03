// Minimal 1D and 2D array containers of the ocean simulation (OceanMaya.h), replacing the Blitz++ arrays.
// The data is stored contiguously in row-major order (the index j of (i, j) runs fastest), which is the layout FFTW expects.
// The memory is allocated with fftwf_malloc(), so it is aligned for the SIMD code of FFTW.
#pragma once

#include <cstddef>
#include <new>
#include <vector>

#include "fftw3.h"

namespace drw
{
	// Allocator of the grids, memory from fftwf_malloc()
	template <typename T>
	struct FftwAllocator
	{
		using value_type = T;

		FftwAllocator() noexcept = default;
		template <typename U> FftwAllocator(const FftwAllocator<U>&) noexcept {}

		T* allocate(std::size_t n)
		{
			void* p = fftwf_malloc(n * sizeof(T));
			if (p == nullptr)
				throw std::bad_alloc();
			return static_cast<T*>(p);
		}

		void deallocate(T* p, std::size_t) noexcept { fftwf_free(p); }

		template <typename U> bool operator==(const FftwAllocator<U>&) const noexcept { return true; }
		template <typename U> bool operator!=(const FftwAllocator<U>&) const noexcept { return false; }
	};

	// 1D array, element access with (i)
	template <typename T>
	class Grid1D
	{
	public:
		void resize(int size) { _data.assign(static_cast<std::size_t>(size), T()); }

		int size() const { return static_cast<int>(_data.size()); }

		T& operator()(int i) { return _data[static_cast<std::size_t>(i)]; }
		const T& operator()(int i) const { return _data[static_cast<std::size_t>(i)]; }

		T* data() { return _data.data(); }
		const T* data() const { return _data.data(); }

	private:
		std::vector<T, FftwAllocator<T>> _data;
	};

	// 2D array with rows() x cols() elements, element access with (row, col)
	template <typename T>
	class Grid2D
	{
	public:
		// The elements are set to zero
		void resize(int rows, int cols)
		{
			_rows = rows;
			_cols = cols;
			_data.assign(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols), T());
		}

		int rows() const { return _rows; }
		int cols() const { return _cols; }
		std::size_t size() const { return _data.size(); }

		T& operator()(int i, int j) { return _data[static_cast<std::size_t>(i) * static_cast<std::size_t>(_cols) + static_cast<std::size_t>(j)]; }
		const T& operator()(int i, int j) const { return _data[static_cast<std::size_t>(i) * static_cast<std::size_t>(_cols) + static_cast<std::size_t>(j)]; }

		T* data() { return _data.data(); }
		const T* data() const { return _data.data(); }

		T* begin() { return _data.data(); }
		T* end() { return _data.data() + _data.size(); }
		const T* begin() const { return _data.data(); }
		const T* end() const { return _data.data() + _data.size(); }

		void fill(const T& value) { _data.assign(_data.size(), value); }

	private:
		int _rows = 0;
		int _cols = 0;
		std::vector<T, FftwAllocator<T>> _data;
	};
}
