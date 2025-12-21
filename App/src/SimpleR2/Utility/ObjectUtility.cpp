#include "SimpleR2/Utility/ObjectUtility.hpp"

#include "SimpleR2/Object/Object.hpp"
#include "SimpleR2/Reflection/Class.hpp"

namespace SR2
{
	ObjectUtility::allocator_type ObjectUtility::AllocatorOf1Byte{};

	void* ObjectUtility::Allocate(size_t _Size)
	{
		static_assert(sizeof(char) == 1);

		if (CanAllocate(_Size))
			return nullptr;

		return traits_type::allocate(AllocatorOf1Byte, _Size);
	}

	void ObjectUtility::Deallocate(Object* _Object)
	{
		traits_type::deallocate(AllocatorOf1Byte, reinterpret_cast<char*>(_Object), 1);
	}

	Object* ObjectUtility::Construct(void* _Ptr, Class* _Class)
	{
		assert(_Ptr && _Class);
		auto _newObject = _Class->ConstructFunc(_Ptr);
		_newObject->ActualClass = _Class;
		return _newObject;
	}

	void ObjectUtility::Destruct(Object* _Object, Class* _Class)
	{
		assert(_Object && _Class);
		assert(_Object->GetClass()->IsSame(_Class));
		_Class->DestructFunc(_Object);
	}

	Object* ObjectUtility::Create(Class* _CreateToClass)
	{
		assert(_CreateToClass);
		void* _ptr = Allocate(_CreateToClass->Size);
		if (!_ptr)
			return nullptr;
		return Construct(_ptr, _CreateToClass);
	}

	void ObjectUtility::Destroy(Object* _Object)
	{
		assert(_Object);
		Destruct(_Object, _Object->GetClass());
		Deallocate(_Object);
	}

	bool ObjectUtility::CanAllocate(size_t _Size)
	{
		return _Size < sizeof(Object);
	}
}
