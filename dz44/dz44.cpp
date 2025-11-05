#include <iostream>
#include "UniquePtr.h"
#include "SharedPtr.h"
int main()
{
	int a = 123;
	UniquePtr<int> uptr(new int{a});
	std::cout << "Address: " << uptr.get() << std::endl;
	std::cout << "Value: " << *uptr << std::endl;
	 

	int b = 213;
	UniquePtr<int> arrPtr(new int{ b });
	uptr = new int{a};
	std::cout << "Address: " << uptr << std::endl;
	std::cout << "Value: " << *uptr << std::endl;


	int* c = uptr.release();
	std::cout << "Address: " << c << std::endl;
	std::cout << "Value: " << *c << std::endl;
	delete c;


	SharedPtr<int> sptr(new int{ 1223 });
	std::cout << "shared ptr value: " << *sptr << std::endl;
	std::cout << "shared ptr address: " << sptr << std::endl;


	SharedPtr<int> sptr2(sptr);
	std::cout << "shared ptr 2 value: " << *sptr2 << std::endl;
	std::cout << "shared ptr 2 address: " << sptr2 << std::endl;


}


