#pragma once

#include <memory>
#include <vector>
#include "Collision/CollisionResult.h"
#include "Component/Transform.h"

class Collider3D;

/// <summary>
/// ゲームで扱うオブジェクトの基底クラス
/// トランスフォームを管理する
/// </summary>
class GameObject
{
public:

	GameObject();
	GameObject(std::unique_ptr<Transform> transform);
	virtual ~GameObject();

	enum class Tag
	{
		None,
		Player,
		Terrain,
		ItemSpawner,
		ItemObject,
	};

	/// <summary>
	/// 重い処理の初期化を行う
	/// 外部から値を受け取る必要がないときなど基本的にここで初期化する
	/// </summary>
	virtual void Init() = 0;

	/// <summary>
	/// 解放される前に呼び出される
	/// </summary>
	virtual void Finalize() {};

	/// <summary>
	/// 毎フレーム呼ばれる更新処理
	/// </summary>
	virtual void Update() = 0;

	/// <summary>
	/// 衝突検知前に呼び出される
	/// </summary>
	virtual void PhysicsUpdate() {};

	/// <summary>
	/// 描画処理を行う
	/// </summary>
	virtual void Draw() {};

	/// <summary>
	/// ImGuiなどのデバッグ用描画処理
	/// </summary>
	virtual void DebugDraw() {};

	/// <summary>
	/// 初期化処理が呼ばれたことがないかチェックし
	/// 1度も呼ばれたことがなければ初期化処理を呼ぶ
	/// </summary>
	void CheckInit();

	/// <summary>
	/// 削除処理が呼ばれているかチェックし
	/// 呼ばれていたら削除を行う
	/// </summary>
	/// <returns>自身を削除するならtrue</returns>
	bool CheckDestroy();

	/// <summary>
	/// 衝突が発生した場合に呼び出される
	/// </summary>
	/// <param name="result">衝突結果情報</param>
	/// <param name="myCollider">自身のコライダ</param>
	/// <param name="oppCollider">相手のコライダ</param>
	virtual void ResolveCollision(const Collision::Result& result, const Collider3D* myCollider, const Collider3D* oppCollider) {}

	/// <summary>
	/// オブジェクトを生成して子オブジェクトに追加する
	/// </summary>
	/// <returns>追加したゲームオブジェクトの生ポインタ</returns>
	template <class T, class... Args>
	requires std::derived_from<T, GameObject>
	T* CreateToChild(Args&&... args);
	
	/// <summary>
	/// 生成済みのオブジェクトを子オブジェクトに追加する
	/// </summary>
	/// <returns>追加したゲームオブジェクトの生ポインタ</returns>
	template <class T>
	requires std::derived_from<T, GameObject>
	T* AddToChild(std::unique_ptr<T> object);

	/// <summary>
	/// ゲームオブジェクトを削除する
	/// 実際の削除は更新処理の後に行われる
	/// </summary>
	void Destroy(GameObject* deleteTarget);

public:

	Transform* GetTransform() const { return mTransform.get(); }

	bool IsActive() const;
	virtual void SetActive(bool flag) { mIsActive = flag; }

	Tag GetTag() const { return mTag; }
	void SetTag(Tag tag) { mTag = tag; }

protected:

	std::unique_ptr<Transform> mTransform;

private:

	bool mIsCalledInit;

	bool mIsCalledDestroy;

	/// <summary>
	/// 更新処理を行うかどうかのフラグ
	/// 非アクティブになるとすべての子オブジェクトも非アクティブになる
	/// </summary>
	bool mIsActive;

	/// <summary>
	/// 衝突検知時などでダウンキャストせずにオブジェクトを識別する為に使用
	/// </summary>
	Tag mTag;
};

template <class T, class... Args>
requires std::derived_from<T, GameObject>
inline T* GameObject::CreateToChild(Args&&... args)
{
	auto ptr = std::make_unique<T>(std::forward<Args>(args)...);

	T* rawPtr = ptr.get();

	rawPtr->GetTransform()->SetupParent(std::move(ptr), mTransform.get());

	return rawPtr;
}

template<class T>
requires std::derived_from<T, GameObject>
inline T* GameObject::AddToChild(std::unique_ptr<T> object)
{
	if (!object) return nullptr;

	T* rawPtr = object.get();

	rawPtr->GetTransform()->SetupParent(std::move(object), mTransform.get());

	return rawPtr;
}
