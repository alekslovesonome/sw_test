#pragma once

#include <cstddef>

namespace sw::game
{
	// A pointer that does NOT own what it points at — it only observes.
	// aka observer_ptr

	template <typename T>
	class non_owning_ptr
	{
	public:
		non_owning_ptr() = default;

		non_owning_ptr(std::nullptr_t) {}

		explicit non_owning_ptr(T* ptr) :
				_ptr(ptr)
		{}

		[[nodiscard]]
		T* get() const
		{
			return _ptr;
		}

		T* operator->() const
		{
			return _ptr;
		}

		T& operator*() const
		{
			return *_ptr;
		}

		explicit operator bool() const
		{
			return _ptr != nullptr;
		}

	private:
		T* _ptr{nullptr};
	};

	template <typename T>
	bool operator==(const non_owning_ptr<T> ptr, std::nullptr_t)
	{
		return ptr.get() == nullptr;
	}

	template <typename T>
	bool operator!=(const non_owning_ptr<T> ptr, std::nullptr_t)
	{
		return !(ptr == nullptr);
	}
}
