# SimpleRuntimeReflection
UnrealEngineライクなクラスの継承関係を構築するためのSiv3D用フレームワークです。`App/archive.bat`を起動すると生成される`SR2`フォルダをプロジェクトに含めてください。`SR2/include/SimpleR2.hpp`をインクルードするだけですべての機能を使用できます。

# 使用方法
## リフレクションへの登録
まずは`DECLARE_CLASS_ROOT`マクロを使用して、リフレクションの基底クラスとなるルートクラスを作成します。マクロの使用はクラス定義の一番上で行うことを推奨しています。
```cpp
class GameObject : public SR2::Object
{
	DECLARE_CLASS_ROOT(GameObject)
public:
};
```

ルートクラスを作成した後は、`DECLARE_CLASS`マクロ使用して、クラスの定義を行っていきます。マクロの引数は第一引数にクラス名、第二引数に親クラス名を指定します。
```cpp
class Actor : public GameObject
{
	DECLARE_CLASS(Actor, GameObject)
public:
};

class Pawn : public Actor
{
	DECLARE_CLASS(Pawn, Actor)
public:
};

class Controller : public Actor
{
	DECLARE_CLASS(Controller, Actor)
public:
};
```
マクロを使用して定義されたクラスはコンパイル時に継承関係が決定されます。
### インターフェースの実装・埋め込み
またSimpleRuntimeReflection(以降は"SR2")はInterfaceの埋め込みにも対応しています。Interfaceクラスの実装も基本的には通常のクラスと変わりありませんが、以下の様に`SR2::Object`を継承する必要がなく、`DECLARE_CLASS`の代わりに`DECLARE_INTERFACE`を使用します。
```cpp
class IInitializable
{
	DECLARE_INTERFACE(IInitializable)
public:
	virtual void Initialize() = 0;
};
```
こうして作成されたInterfaceの埋め込みには`IMPLEMENT_INTERFACE`マクロを使用します。このマクロは必ず`DECLARE_CLASS`後で使用しなければなりません。
```cpp
class Actor : public Object, public IInitializable
{
	DECLARE_CLASS(Actor, Object)
	IMPLEMENT_INTERFACE(IInitializable)
public:
	virtual void Initialize()override {}
};
```

## リフレクションに登録されたオブジェクトの生成・破棄
SR2に登録されたクラスは`ObjectUtility構造体`の関使用して生成と破棄を行わなければなりません。難しい準備などは必要なく、以下のような形で簡単に操作が可能です。
```cpp
GameObject* _object = static_cast<GameObject*>(SR2::ObjectUtility::Create(GameObject::StaticClass()));
{
    /*なんかの処理*/
}
SR2::ObjectUtility::Destroy(_object);
```