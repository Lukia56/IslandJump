#pragma once

#include <functional>
#include <vector>
#include "Ray.h"

class Collider3D;

/// <summary>
/// 衝突を検知し結果を送信するクラス
/// </summary>
class CollisionManager
{
private:

	CollisionManager() = default;
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator=(const CollisionManager&) = delete;
	CollisionManager(CollisionManager&&) = delete;
	CollisionManager& operator=(CollisionManager&&) = delete;

public:

	~CollisionManager() = default;

	/// <summary>
	/// <para>登録されたすべてのコライダ同士の衝突を調べる</para>
	/// <para>所有者が非アクティブであったり、お互いの所有者が同じなら調べない</para>
	/// </summary>
	void CheckAllCollision();

	/// <summary>
	/// レイに衝突したオブジェクトとの情報を取得する
	/// レイの始点からの距離の昇順で返す
	/// </summary>
	std::vector<Collision::RaycastResult> Raycast(const Collision::Ray& ray);
	std::vector<Collision::RaycastResult> Raycast(const Collision::Ray& ray, std::function<bool(Collider3D*)> pred);

	/// <summary>
	/// 衝突検知を行うリストに登録する
	/// </summary>
	/// <param name="collider">登録したいコライダ</param>
	void Register(Collider3D* collider);
	/// <summary>
	/// 衝突検知を行うリストから登録解除する
	/// </summary>
	/// <param name="collider">登録解除したいコライダ</param>
	void Unregister(Collider3D* collider);

	static CollisionManager& GetInstance();

private:

	bool CheckEnabled(Collider3D* collider) const;

	bool IsExpectCheck(Collider3D* colliderA, Collider3D* colliderB) const;

private:

	std::vector<Collider3D*> mColliders;
};
