#pragma once
#include <iostream>
template<typename T>
class UniquePtr
{
	T* ptr_;

public:
	UniquePtr(T* ptr) : ptr_{ ptr } {}

	UniquePtr(UniquePtr&& rhs)
	{
		ptr_ = rhs.ptr_;
		rhs.ptr_ = nullptr;
	}
	UniquePtr& operator=(UniquePtr&& rhs) noexcept
	{
		delete ptr_;
		ptr_ = rhs.ptr_;
		rhs.ptr_ = nullptr;
		return *this;
	}
	friend std::ostream& operator<<(std::ostream& os, const UniquePtr& rhs)
	{
		os << rhs.ptr_;
		return os;
	}
	auto& operator*() const 
	{
		return *ptr_;
	}
	auto& operator->() const
	{
		return ptr_;
	}
	auto get() const
	{
		return ptr_;
	}
	T* release()
	{
		T* temp = ptr_;
		ptr_ = nullptr;
		return temp;
	}
	~UniquePtr()
	{
		delete ptr_;
	}
};

