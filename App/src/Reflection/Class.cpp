#include "Reflection/Class.hpp"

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

	void ClassRegisterBase::Register(Name _InName, Class* _InClass)
	{
		assert(_InClass && _InClass->GetName() == _InName);
		assert(!Internal::GetClassTable().contains(_InName));
		auto& _classTable = Internal::GetClassTable();
		_classTable.emplace(_InName, _InClass);
	}
}
