# include <Siv3D.hpp> // Siv3D v0.6.16

#include "SimpleR2.hpp"

namespace Sample
{
	class Object : public SR2::Object
	{
		DECLARE_CLASS_ROOT(Object)
	public:
	};

	class System : public SR2::Object
	{
		DECLARE_CLASS_ROOT(System)
	public:
	};

	class IInitializable
	{
		DECLARE_INTERFACE(IInitializable)
	public:
		virtual void Initialize() = 0;
	};

	class Actor : public Object, public IInitializable
	{
		DECLARE_CLASS(Actor, Object)
		IMPLEMENT_INTERFACE(IInitializable)
	public:

		virtual void Initialize()override {}

	};

	class Pawn : public Actor
	{
		DECLARE_CLASS(Pawn, Actor)
	public:
	};

	class GameSystem : public System
	{
		DECLARE_CLASS(GameSystem, System)
	public:
	};

	class InputSystem : public System
	{
		DECLARE_CLASS(InputSystem, System)
	public:
	};
}

void Main()
{
	{
		Console << U"View \"Object\" inheritance list ";
		Array<SR2::Class*> _outClasses;
		SR2::ClassUtility::GetAllRegisteredClassOf(_outClasses, Sample::Object::StaticClass());
		for (auto& _cls : _outClasses)
		{
			StringView _className = *_cls->GetName();
			StringView _parentName = _cls->GetSuper() ? *_cls->GetSuper()->GetName() : U"null"_sv;
			Console << U"class {} : {}"_fmt(_className, _parentName);
		}

		Console.writeln();

		Sample::Object* _object = static_cast<Sample::Object*>(SR2::ObjectUtility::Create(Sample::Pawn::StaticClass()));
		if (_object && _object->IsA<Sample::Actor>())
		{
			Console << SR2_NAMEOF(Sample::Object* _object);
			Console << U"class: {}"_fmt(*_object->GetClass()->GetName());
		}
		SR2::ObjectUtility::Destroy(_object);
	}

	Console << U"\n";

	{
		Console << U"View \"System\" inheritance list ";
		Array<SR2::Class*> _outClasses;
		SR2::ClassUtility::GetAllRegisteredClassOf(_outClasses, Sample::System::StaticClass());
		for (auto& _cls : _outClasses)
		{
			StringView _className = *_cls->GetName();
			StringView _parentName = _cls->GetSuper() ? *_cls->GetSuper()->GetName() : U"null"_sv;
			Console << U"class {} : {}"_fmt(_className, _parentName);
		}
	}

	Console << U"\n";

	{
		Console << U"View \"IInitializable\" inheritance list ";
		Array<SR2::Class*> _outClasses;
		SR2::ClassUtility::GetAllRegisteredClassWithInterface(_outClasses, Sample::IInitializable::StaticClass());
		for (auto& _cls : _outClasses)
		{
			StringView _className = *_cls->GetName();
			Console << U"class {}"_fmt(_className);
		}
	}

	while (System::Update())
	{
		
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
