#pragma once
#include <iostream>
template<typename T>
class SharedPtr
{
	T* ptr_;	
	int* ref_count_;
public:
	SharedPtr(T* ptr) : ptr_{ ptr }, ref_count_{ new int(1)} {}
	SharedPtr(const SharedPtr& rhs)
	{
		this->ptr_ = rhs.ptr_;
		this->ref_count_ = rhs.ref_count_;
		++(*ref_count_);
	}
	SharedPtr(SharedPtr&& rhs)
	{
		ptr_ = rhs.ptr_;
		ref_count_ = rhs.ref_count_;
		rhs.ptr_ = nullptr;
		rhs.ref_count_ = nullptr;
	}
	SharedPtr& operator=(const SharedPtr& rhs)
	{
		if (ref_count_ && --(*ref_count_) == 0)
		{
			delete ptr_;
			delete ref_count_;
		}
		ptr_ = rhs.ptr_;
		ref_count_ = rhs.ref_count_;
		++(*ref_count_);
		
		return *this;
	}

	SharedPtr& operator=(SharedPtr&& rhs)
	{
		if (ref_count_ && --(*ref_count_) == 0)
		{
			delete ptr_;
			delete ref_count_;
		}

		ptr_ = rhs.ptr_;
		ref_count_ = rhs.ref_count_;
		rhs.ptr_ = nullptr;
		rhs.ref_count_ = nullptr;

		return *this;
	}
	friend std::ostream& operator<<(std::ostream& os, const SharedPtr& rhs)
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
	~SharedPtr()
	{
		if (ref_count_)
		{
			--(*ref_count_);
			if (*ref_count_ == 0)
			{
				delete ptr_;
				delete ref_count_;
			}
		}
	}

};

