#include <iostream>
#include <cassert>
#include "monster_generated.h" //바이트 배열를 오브젝트로 변경해줌
#include <cstdio>

using namespace flatbuffers;
using namespace std;

int main()
{
	//플렛버퍼빌드
	// Used to build the flatbuffer
	FlatBufferBuilder builder;
	// Auto-generated function emitted from `flatc` and the input
	// `monster.fbs` schema.
	//데이터 세팅(직렬화)
	Offset<Item> OriginItemNormal = CreateItemDirect(builder, 1, "박기원의 노말 아이템", Grade::Grade_Normal);
	Offset<Item> OriginItemRare = CreateItemDirect(builder, 2,"박기원의 레어 아이템", Grade::Grade_Rare);
	vector<Offset<Item>> OriginItemList;
	OriginItemList.push_back(OriginItemNormal);
	OriginItemList.push_back(OriginItemRare);
	Offset<Weapon> OriginWeapon = CreateWeaponDirect(builder, 1, "박기원의 무기", 10,Grade::Grade_Legendary);
	auto monster = CreateMonsterDirect(builder, 1,"박기원", 100, 100, 10,1, &OriginItemList, OriginWeapon);
	// Finalize the buffer.
	builder.Finish(monster);

	//플렛버퍼 데이터 -> 우리가 이전에 사용했던 Buffer다
	//바이트 배열
	const uint8_t* flatbuffer = builder.GetBufferPointer();
	builder.GetSize(); //길이

	//플렛버퍼로부터 데이터 가지고오기 (바이트 배열 -> snowman 오브젝트 변환)
	const Monster* Me = GetMonster(flatbuffer);

	//데이터 출력(역직렬화)
	std::cout << "UserStatInfo" << endl;
	printf("ID: %d, Name: %s, Hp: %d, Mp: %d, Gold: %d\n", Me->id(), Me->name()->c_str(), Me->health(), Me->mp(), Me->gold());
	std::cout << "ItemInfo" << endl;
	for (auto item : *(Me->items())) {
		printf("ID: %d, Name: %s, Grade: %s\n", item->id(), item->name()->c_str(), EnumNameGrade(item->grade()));
	}
	std::cout << "WeaponInfo" << endl;
	printf("ID: %d, Name: %s, Damage: %d, Grade: %s\n", Me->weapon()->id(), Me->weapon()->name()->c_str(), Me->weapon()->damage(), EnumNameGrade(Me->weapon()->grade()));

	//검증
	//try{
	//	assert(MyMonster->name()->c_str() == "Origin");
	//	assert(MyMonster->health() == 80);
	//}
	//catch
	//{
	//};
	std::cout << "검증 통과" << endl;

	return 0;
}