#include "SimpleR2/Reflection/Class.hpp"
#include "SimpleR2/Interface/Interface.hpp"

#include <Siv3D/HashTable.hpp>

namespace SR2
{
	namespace Internal
	{
		static s3d::HashTable<Name, Class*>& GetClassTable()
		{
			static s3d::HashTable<Name, Class*> _staticClassTable;
			return _staticClassTable;
		}

		const s3d::HashTable<Name, Class*>& GetClassTableView()
		{
			return GetClassTable();
		}
	}

	bool Class::IsChildOf(const Class* _CheckBaseClass, bool _bIgnoreBase) const
	{
		if (!_bIgnoreBase && IsSame(_CheckBaseClass))
		{
			return true;
		}
		return SuperClass && SuperClass->IsChildOf(_CheckBaseClass);
	}

	void Class::ImplementInterface(Class* _InterfaceClass)
	{
		assert(_InterfaceClass);
		if (!_InterfaceClass->IsChildOf(Interface::StaticClass()))
			assert(!"A class is not an interface.");
		if (Interfaces.contains(_InterfaceClass))
			assert(!"This Interface has already been registered.");
		Interfaces.emplace(_InterfaceClass);
	}

	void ClassRegisterBase::Register(Name _InName, Class* _InClass)
	{
		assert(_InClass && _InClass->GetName() == _InName);
		assert(!Internal::GetClassTable().contains(_InName));
		auto& _classTable = Internal::GetClassTable();
		_classTable.emplace(_InName, _InClass);
	}
}
