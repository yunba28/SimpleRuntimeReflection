#pragma once
#include "SimpleR2/Common/SimpleR2Fwd.hpp"

#include <memory>

namespace SR2
{
	struct ObjectUtility
	{
		using allocator_type = std::allocator<char>;
		using traits_type = std::allocator_traits<allocator_type>;

		static void*	Allocate(size_t _Size);
		static void		Deallocate(Object* _Object);

		static Object*	Construct(void* _Ptr, Class* _Class);
		static void		Destruct(Object* _Object, Class* _Class);

		static Object*	Create(Class* _CreateToClass);
		static void		Destroy(Object* _Object);

	private:

		static bool		CanAllocate(size_t _Size);

	private:

		static allocator_type AllocatorOf1Byte;

	};
}
