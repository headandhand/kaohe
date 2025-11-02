#include <doctest/doctest.h>
#include <dictionary/dictionary.h>

#include <algorithm>
#include <string>

TEST_CASE("Dictionary - Basic Operations") {
  using namespace dictionary;

  Dictionary<std::string, int> dict;

  // 测试空字典
  CHECK(dict.empty() == true);
  CHECK(dict.size() == 0);

  // 测试插入
  dict.insert("one", 1);
  dict.insert("two", 2);
  dict.insert("three", 3);

  CHECK(dict.size() == 3);
  CHECK(dict.empty() == false);

  // 测试包含
  CHECK(dict.contains("one") == true);
  CHECK(dict.contains("four") == false);

  // 测试获取值
  auto value1 = dict.get("one");
  CHECK(value1.has_value() == true);
  CHECK(value1.value() == 1);

  auto value4 = dict.get("four");
  CHECK(value4.has_value() == false);

  // 测试运算符 []
  CHECK(dict["two"] == 2);
  dict["four"] = 4;
  CHECK(dict.size() == 4);
  CHECK(dict["four"] == 4);

  // 测试删除
  bool removed = dict.remove("three");
  CHECK(removed == true);
  CHECK(dict.size() == 3);
  CHECK(dict.contains("three") == false);

  bool removed_again = dict.remove("three");
  CHECK(removed_again == false);

  // 测试清空
  dict.clear();
  CHECK(dict.empty() == true);
  CHECK(dict.size() == 0);
}

TEST_CASE("Dictionary - Keys and Values") {
  using namespace dictionary;

  Dictionary<std::string, std::string> dict;

  dict.insert("name", "Alice");
  dict.insert("city", "Beijing");
  dict.insert("country", "China");

  auto keys = dict.keys();
  CHECK(keys.size() == 3);
  CHECK(std::find(keys.begin(), keys.end(), "name") != keys.end());
  CHECK(std::find(keys.begin(), keys.end(), "city") != keys.end());
  CHECK(std::find(keys.begin(), keys.end(), "country") != keys.end());

  auto values = dict.values();
  CHECK(values.size() == 3);
  CHECK(std::find(values.begin(), values.end(), "Alice") != values.end());
  CHECK(std::find(values.begin(), values.end(), "Beijing") != values.end());
  CHECK(std::find(values.begin(), values.end(), "China") != values.end());
}

TEST_CASE("Dictionary - Update Values") {
  using namespace dictionary;

  Dictionary<std::string, int> dict;

  dict.insert("count", 10);
  CHECK(dict["count"] == 10);

  // 更新值
  dict.insert("count", 20);
  CHECK(dict["count"] == 20);

  // 使用运算符更新
  dict["count"] = 30;
  CHECK(dict["count"] == 30);
}

TEST_CASE("Dictionary - Different Types") {
  using namespace dictionary;

  // 测试整数键值对
  Dictionary<int, int> intDict;
  intDict.insert(1, 100);
  intDict.insert(2, 200);
  CHECK(intDict.get(1).value() == 100);
  CHECK(intDict.get(2).value() == 200);

  // 测试整数键，字符串值
  Dictionary<int, std::string> mixedDict;
  mixedDict.insert(1, "first");
  mixedDict.insert(2, "second");
  CHECK(mixedDict.get(1).value() == "first");
  CHECK(mixedDict.get(2).value() == "second");
}

TEST_CASE("Dictionary - Move Semantics") {
  using namespace dictionary;

  Dictionary<std::string, std::string> dict;

  std::string key = "key";
  std::string value = "value";

  dict.insert(std::move(key), std::move(value));

  // key 和 value 应该被移动（可能为空或处于有效但未指定状态）
  CHECK(dict.contains("key") == true);
  CHECK(dict.get("key").value() == "value");
}

TEST_CASE("Dictionary - Const Access") {
  using namespace dictionary;

  Dictionary<std::string, int> dict;
  dict.insert("test", 42);

  const Dictionary<std::string, int>& constDict = dict;

  // 测试 const 版本的 get
  auto value = constDict.get("test");
  CHECK(value.value() == 42);

  // 测试 const 版本的 contains
  CHECK(constDict.contains("test") == true);
  CHECK(constDict.contains("missing") == false);

  // 测试 const 版本的 size 和 empty
  CHECK(constDict.size() == 1);
  CHECK(constDict.empty() == false);

  // 测试 const 版本的运算符 []
  CHECK(constDict["test"] == 42);
}
