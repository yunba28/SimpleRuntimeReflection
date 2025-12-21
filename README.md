# SimpleRuntimeReflection
UnrealEngineライクなクラスの継承関係を構築するためのSiv3D用フレームワークです。`App/include`および`App/src`を丸々プロジェクトに含めるだけで使用できます。
`App/include/SimpleR2.hpp`をインクルードするだけですべての機能を使用できます。

# 使用方法
## リフレクションへの登録
まずは`DECLARE_CLASS_ROOT`マクロを使用して、リフレクションの基底クラスとなるルートクラスを作成します。マクロの使用はクラス定義の一番上で行うことを推奨しています。
```cpp
class MyGameObject : public SR2::Object
{
	DECLARE_CLASS_ROOT(MyGameObject)
public:
};
```

ルートクラスを作成した後は、`DECLARE_CLASS`マクロ使用して、クラスの定義を行っていきます。マクロの引数は第一引数にクラス名、第二引数に親クラス名を指定します。
```cpp
class Actor : public Object
{
	DECLARE_CLASS(Actor, Object)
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

## リフレクションに登録されたオブジェクトの生成・破棄
SimpleRuntimeReflection(以降は"SR2")に登録されたクラスは`ObjectUtility構造体`の関数を使用して生成と破棄を行わなければなりません。難しい準備などは必要なく、以下のような形で簡単に操作が可能です。
```cpp
MyGameObject* _object = static_cast<MyGameObject*>(SR2::ObjectUtility::Create(MyGameObject::StaticClass()));
{
    /*なんかの処理*/
}
SR2::ObjectUtility::Destroy(_object);
```