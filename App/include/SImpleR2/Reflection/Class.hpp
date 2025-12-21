#pragma once
#include "SimpleR2/Common/SimpleR2Fwd.hpp"
#include "SimpleR2/Common/Name.hpp"
#include "SimpleR2/Utility/UtilityMacros.hpp"

#include <Siv3D/HashSet.hpp>
#include <Siv3D/HashTable.hpp>

#include <cassert>

// foward declare
namespace s3d
{
	template <class Type, class Allocator> class Array;
}

namespace SR2
{
	class Class final
	{
	public:

		template<class T>
		friend class ClassRegister;

		friend struct ObjectUtility;

		friend class Interface;

		using construct_func = Object*(*)(void*);
		using destruct_func = void(*)(Object*);

		Class() = default;
		~Class() = default;

	public:

		Name GetName()const { return ClassName; }
		size_t GetHash()const { return ClassName.GetHash(); }

		Class* GetRoot()const { return RootClass; }
		Class* GetSuper()const { return SuperClass; }

		bool IsRoot()const { return RootClass == this; }
		bool IsDescendantOfRoot(const Class* _CheckClass)const
		{
			return _CheckClass && _CheckClass->IsRoot() && _CheckClass->IsSame(RootClass);
		}
		template<class T>
		bool IsDescendantOfRoot()const
		{
			return IsDescendantOfRoot(T::StaticClass());
		}

		bool IsSame(const Class* _CheckClass)const
		{
			return _CheckClass && (GetHash() == _CheckClass->GetHash());
		}
		template<class T>
		bool IsSame()const
		{
			return IsSame(T::StaticClass());
		}

		bool IsChildOf(const Class* _CheckBaseClass, bool _bIgnoreBase = false)const;
		template<class T>
		bool IsChildOf(bool _bIgnoreBase = false)const
		{
			return IsChildOf(T::StaticClass(), _bIgnoreBase);
		}

		bool Implements(const Class* _InterfaceClass)const
		{
			return Interfaces.contains(_InterfaceClass);
		}
		template<class T>
		bool Implements()const
		{
			return Implements(T::StaticClass());
		}

		bool IsAbstract()const { return bIsAbstract; }
		bool IsFinal()const { return bIsFinal; }

	private:

		template<class ThisClassT>
		void SetupClassInfo(std::type_identity<ThisClassT>, const char32_t* _InClassName)
		{
			assert(!std::is_final_v<ThisClassT>);

			ClassName = Name(_InClassName);
			RootClass = this;
			SuperClass = nullptr;

			Size = sizeof(ThisClassT);

			bIsAbstract = std::is_abstract_v<ThisClassT>;
			bIsFinal = std::is_final_v<ThisClassT>;

			if constexpr (std::is_default_constructible_v<ThisClassT>)
			{
				if (!bIsAbstract)
				{
					ConstructFunc = [](void* _Ptr)
					{
						return static_cast<Object*>(new(_Ptr) ThisClassT());
					};

					DestructFunc = [](Object* _Object)
					{
						static_cast<ThisClassT*>(_Object)->~ThisClassT();
					};
				}
			}
		}

		template<class ThisClassT, class SuperClassT>
		void SetupClassInfo(std::is_base_of<SuperClassT, ThisClassT> _bIsBaseOf, const char32_t* _InClassName)
		{
			assert(_bIsBaseOf.value);

			Class* _superClass = StaticClass<SuperClassT>();
			assert(_superClass);
			assert(!_superClass->bIsFinal);

			ClassName = Name(_InClassName);
			RootClass = _superClass->RootClass;
			SuperClass = _superClass;
			Interfaces = SuperClass->Interfaces;

			Size = sizeof(ThisClassT);

			bIsAbstract = std::is_abstract_v<ThisClassT>;
			bIsFinal = std::is_final_v<ThisClassT>;

			if constexpr (std::is_default_constructible_v<ThisClassT>)
			{
				if (!bIsAbstract)
				{
					ConstructFunc = [](void* _Ptr)
					{
						return static_cast<Object*>(new(_Ptr) ThisClassT());
					};

					DestructFunc = [](Object* _Object)
					{
						static_cast<ThisClassT*>(_Object)->~ThisClassT();
					};
				}
			}
		}

		void ImplementInterface(Class* _InterfaceClass);

	private:

		Name ClassName{ NameNone };

		Class* RootClass{ nullptr };
		Class* SuperClass{ nullptr };

		s3d::HashSet<Class*> Interfaces{};

		construct_func ConstructFunc{ nullptr };
		destruct_func  DestructFunc{ nullptr };

		size_t Size{0ui64};

		bool bIsAbstract{ false };
		bool bIsFinal{ false };

	};

	namespace Internal
	{
		template<class T>
		Class* StaticClass_Internal()
		{
			static Class _staticClass;
			return &_staticClass;
		}
	}

	class ClassRegisterBase
	{
	protected:
		ClassRegisterBase() = default;
		static void Register(Name _InName, Class* _InClass);
	};

	template<class RegisterClassT>
	class ClassRegister : public ClassRegisterBase
	{
	private:
		friend typename RegisterClassT;
		ClassRegister(const char32_t* _RegisterClassName)
		{
			assert(!bRegistered);

			Class* _registerClass = Internal::StaticClass_Internal<RegisterClassT>();
			assert(_registerClass);

			_registerClass->SetupClassInfo(std::type_identity<RegisterClassT>{}, _RegisterClassName);
			ClassRegisterBase::Register(_RegisterClassName, _registerClass);

			bRegistered = true;
		}
		template<class SuperClassT>
		ClassRegister(std::is_base_of<SuperClassT, RegisterClassT> _bIsBaseOf, const char32_t* _RegisterClassName)
		{
			assert(!bRegistered);

			Class* _registerClass = Internal::StaticClass_Internal<RegisterClassT>();
			assert(_registerClass);

			_registerClass->SetupClassInfo(_bIsBaseOf, _RegisterClassName);
			ClassRegisterBase::Register(_RegisterClassName, _registerClass);

			bRegistered = true;
		}
	public:
		static bool IsRegistered()
		{
			return bRegistered;
		}
	private:
		static inline bool bRegistered = false;
	};

	template<class T>
	Class* StaticClass()
	{
		// This class is unregistered. Use the DECLARE_CLASS macro after defining the class.
		assert(ClassRegister<T>::IsRegistered());
		return Internal::StaticClass_Internal<T>();
	}

	namespace Internal
	{
		const s3d::HashTable<Name, Class*>& GetClassTableView();
	}
}
