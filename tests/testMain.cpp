#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "../jwrap/jwrap.hpp"
#include "../jwrap/yyjson/yyjson.c"
#include "../jwrap/yyjson/yyjson.h"

#include <array>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

struct City
{
	std::string name;
};

JW_JSON_OBJECT(City, name)

struct Resident
{
	std::string name;
	std::optional<City> city;
	std::vector<std::string> tags;
};

JW_JSON_OBJECT(Resident, name, city, tags)

enum class Status
{
	Ok,
	Error,
	Hidden,
};

JW_JSON_ENUM(Status, Ok, Error)

enum Color
{
	Red,
	Green,
	Blue,
};

JW_JSON_ENUM(Color, Red, Green, Blue)

enum class Only
{
	Yes,
};

JW_JSON_ENUM(Only, Yes)

enum class Many
{
	E0, E1, E2, E3, E4, E5, E6, E7, E8, E9, E10, E11, E12, E13, E14, E15,
	E16, E17, E18, E19, E20, E21, E22, E23, E24, E25, E26, E27, E28, E29, E30, E31,
};

JW_JSON_ENUM(Many, E0, E1, E2, E3, E4, E5, E6, E7, E8, E9, E10, E11, E12, E13, E14, E15, E16, E17, E18, E19, E20, E21,
	E22, E23, E24, E25, E26, E27, E28, E29, E30, E31)

struct Task
{
	Status status;
	std::optional<Status> note;
	std::vector<Color> colors;
};

JW_JSON_OBJECT(Task, status, note, colors)

using StringMap = std::map<std::string, int>;
using StringPairs = std::vector<std::pair<std::string, int>>;
using IntMap = std::map<int, int>;
using TwoInts = std::array<int, 2>;

struct Circle
{
	double radius;
};

struct Rect
{
	double w;
	double h;
};

JW_JSON_OBJECT(Circle, radius)
JW_JSON_OBJECT(Rect, w, h)

using Shape = std::variant<Circle, Rect>;

JW_JSON_VARIANT_TAG(Shape, type, circle, rect)

struct KeyCircle
{
	double radius;
};

struct KeyRect
{
	double w;
	double h;
};

JW_JSON_OBJECT(KeyCircle, radius)
JW_JSON_OBJECT(KeyRect, w, h)

using ShapeKey = std::variant<KeyCircle, KeyRect>;

JW_JSON_VARIANT_KEY(ShapeKey, circle, rect)

using Setting = std::variant<int, std::string>;

JW_JSON_VARIANT_KEY(Setting, number, text)

using NumberOrCircle = std::variant<int, Circle>;

JW_JSON_VARIANT_TAG(NumberOrCircle, type, number, circle)

struct Drawing
{
	std::string name;
	Shape shape;
};

JW_JSON_OBJECT(Drawing, name, shape)

struct Figure
{
	std::string name;
	std::string type;
	Shape shape;
};

JW_JSON_VARIANT_PARENT_TAG(Figure, type, shape)
JW_JSON_OBJECT(Figure, name, type, shape)

struct Badge
{
	std::string name;
	std::string kind;
	Shape shape;
};

JW_JSON_VARIANT_PARENT_TAG(Badge, kind, shape)
JW_JSON_OBJECT(Badge, name, kind, shape)

struct Preference
{
	std::string name;
	Setting setting;
};

JW_JSON_VARIANT_PARENT_KEY(Preference, setting)
JW_JSON_OBJECT(Preference, name, setting)

struct CollidingPreference
{
	std::string number;
	Setting setting;
};

JW_JSON_VARIANT_PARENT_KEY(CollidingPreference, setting)
JW_JSON_OBJECT(CollidingPreference, number, setting)

struct LabeledPreference
{
	std::string name;
	std::string type;
	Shape shape;
	Setting setting;
};

JW_JSON_VARIANT_PARENT_TAG(LabeledPreference, type, shape)
JW_JSON_VARIANT_PARENT_KEY(LabeledPreference, setting)
JW_JSON_OBJECT(LabeledPreference, name, type, shape, setting)

struct Lone
{
	int n;
};

JW_JSON_OBJECT(Lone, n)

using LoneShape = std::variant<Lone>;

JW_JSON_VARIANT_TAG(LoneShape, kind, lone)

using Eight = std::variant<std::array<int, 1>,
	std::array<int, 2>,
	std::array<int, 3>,
	std::array<int, 4>,
	std::array<int, 5>,
	std::array<int, 6>,
	std::array<int, 7>,
	std::array<int, 8>>;

JW_JSON_VARIANT_KEY(Eight, a, b, c, d, e, f, g, h)

struct WideObject
{
	int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15;
	int f16, f17, f18, f19, f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31;
};

JW_JSON_OBJECT(WideObject, f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19, f20,
	f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31)

struct WideArray
{
	int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15;
	int f16, f17, f18, f19, f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31;
};

JW_JSON_ARRAY(WideArray, f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19, f20,
	f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31)

struct WideBase
{
	int base;
};

JW_JSON_OBJECT(WideBase, base)

struct WideDerived : WideBase
{
	int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15;
	int f16, f17, f18, f19, f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31;
};

JW_JSON_OBJECT_DERIVED(WideDerived, WideBase, f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16,
	f17, f18, f19, f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31)

using ThirtyTwo = std::variant<std::array<int, 1>,
	std::array<int, 2>,
	std::array<int, 3>,
	std::array<int, 4>,
	std::array<int, 5>,
	std::array<int, 6>,
	std::array<int, 7>,
	std::array<int, 8>,
	std::array<int, 9>,
	std::array<int, 10>,
	std::array<int, 11>,
	std::array<int, 12>,
	std::array<int, 13>,
	std::array<int, 14>,
	std::array<int, 15>,
	std::array<int, 16>,
	std::array<int, 17>,
	std::array<int, 18>,
	std::array<int, 19>,
	std::array<int, 20>,
	std::array<int, 21>,
	std::array<int, 22>,
	std::array<int, 23>,
	std::array<int, 24>,
	std::array<int, 25>,
	std::array<int, 26>,
	std::array<int, 27>,
	std::array<int, 28>,
	std::array<int, 29>,
	std::array<int, 30>,
	std::array<int, 31>,
	std::array<int, 32>>;

JW_JSON_VARIANT_KEY(ThirtyTwo, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19,
	a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31)

struct TuplePoint
{
	int x;
	std::optional<int> y;
	std::optional<int> z;
};

JW_JSON_ARRAY(TuplePoint, x, y, z)

struct TailRequired
{
	std::optional<int> a;
	int b;
};

JW_JSON_ARRAY(TailRequired, a, b)

struct AllOptional
{
	std::optional<int> a;
	std::optional<int> b;
};

JW_JSON_ARRAY(AllOptional, a, b)

struct Placed
{
	std::string name;
	TuplePoint position;
};

JW_JSON_OBJECT(Placed, name, position)

struct Chain
{
	int n;
	std::vector<Chain> rest;
};

JW_JSON_ARRAY(Chain, n, rest)

struct SchemaPoint
{
	int x;
	int y;
};

namespace jw
{
	template <> struct Converter<SchemaPoint>
	{
		static Value encode(const SchemaPoint& point)
		{
			Value result = array();
			result.push(point.x).push(point.y);
			return result;
		}

		static SchemaPoint decode(const Value& value)
		{
			if (!value.is_array() || value.size() != 2) throw type_error("Expected JSON array [x, y]");

			return SchemaPoint{value.at<int>(0), value.at<int>(1)};
		}

		static void override_decode(SchemaPoint& point, const Value& value)
		{
			if (value.is_object())
			{
				if (!value.has_key("$replace") || !value["$replace"].is_bool() || !value["$replace"].get<bool>())
				{
					throw type_error("$replace must be true");
				}

				if (!value.has_key("$value")) throw missing_key("Missing JSON key: $value");

				point = decode(value["$value"]);
				return;
			}

			if (!value.is_array() || value.size() > 2) throw type_error("Expected JSON array [x, y]");

			if (value.size() > 0) point.x = value.at<int>(0);
			if (value.size() > 1) point.y = value.at<int>(1);
		}

		static Value schema() { return schema::array(schema::integer(), 2, 2); }
	};
}

struct SchemaMarker
{
	std::string name;
	SchemaPoint position;
};

JW_JSON_OBJECT(SchemaMarker, name, position)

struct BareSchema
{
	int n;
};

namespace jw
{
	template <> struct StructTraits<BareSchema>
	{
		static constexpr auto fields() { return std::make_tuple(std::make_pair("n", &BareSchema::n)); }
	};
}

struct Node
{
	std::string name;
	std::vector<Node> children;
};

JW_JSON_OBJECT(Node, name, children)

struct Loop
{
	std::vector<Loop> kids;
};

namespace jw
{
	template <> struct StructTraits<Loop>
	{
		static constexpr auto fields() { return std::make_tuple(std::make_pair("kids", &Loop::kids)); }
	};
}

struct Address
{
	std::string city;
	int zip;
};

JW_JSON_OBJECT(Address, city, zip)

struct Person
{
	std::string name;
	int age;
	std::optional<Address> home;
};

JW_JSON_OBJECT(Person, name, age, home)

struct Spot
{
	int x;
	std::optional<int> y;
	std::optional<Address> place;
};

JW_JSON_ARRAY(Spot, x, y, place)

struct LabeledAddress : Address
{
	std::string label;
};

JW_JSON_OBJECT_DERIVED(LabeledAddress, Address, label)

struct MarkedAddress : LabeledAddress
{
	std::string mark;
};

JW_JSON_OBJECT_DERIVED(MarkedAddress, LabeledAddress, mark)

struct PostalAddress : Address
{
};

JW_JSON_OBJECT_DERIVED(PostalAddress, Address)

struct Point
{
	int x;
	std::optional<int> y;
	std::optional<int> z;
};

JW_JSON_ARRAY(Point, x, y, z)

struct WeightedPoint : Point
{
	std::optional<int> w;
};

JW_JSON_ARRAY_DERIVED(WeightedPoint, Point, w)

struct LabeledPoint : Point
{
	std::string label;
};

JW_JSON_ARRAY_DERIVED(LabeledPoint, Point, label)

struct MarkedPoint : WeightedPoint
{
	std::string label;
};

JW_JSON_ARRAY_DERIVED(MarkedPoint, WeightedPoint, label)

struct SamePoint : Point
{
};

JW_JSON_ARRAY_DERIVED(SamePoint, Point)

struct Place : std::variant<Address, Point>
{
	using variant::variant;
};

JW_JSON_VARIANT_KEY(Place, address, point)

struct AddressKind : std::variant<Address, LabeledAddress>
{
	using variant::variant;
};

JW_JSON_VARIANT_TAG(AddressKind, type, address, labeled)

using AddressKindAlias = std::variant<Address, LabeledAddress>;

JW_JSON_VARIANT_TAG(AddressKindAlias, type, address, labeled)

struct Item;

struct Repeat
{
	std::vector<Item> items;
};

JW_JSON_OBJECT(Repeat, items)

struct Item : std::variant<std::string, Repeat>
{
	using variant::variant;
};

JW_JSON_VARIANT_KEY(Item, text, repeat)

JW_JSON_CREATE_TYPE(Email, std::string, jw::schema::ref("KnownEmail"))

JW_JSON_CREATE_TYPE(Age, int, jw::schema::integer().minimum(18).maximum(99))

JW_JSON_CREATE_TYPE(Tags, std::vector<std::string>, jw::schema::array(jw::schema::string(), 0, 5))

struct Mailbox
{
	Email email;
};

JW_JSON_OBJECT(Mailbox, email)

TEST_CASE("parse errors and read flags")
{
	CHECK_THROWS_AS(jw::parse("{"), jw::parse_error);

	CHECK_THROWS_AS(jw::parse(R"({ "a": 1, })"), jw::parse_error);
	CHECK(jw::parse(R"({ "a": 1, })", jw::e_read_flag::allow_trailing_commas).get<int>("a") == 1);

	CHECK_THROWS_AS(jw::parse(R"({ /*note*/ "a": 1 })"), jw::parse_error);
	CHECK(jw::parse(R"({ /*note*/ "a": 1 })", jw::e_read_flag::allow_comments).get<int>("a") == 1);

	const auto both = jw::parse(R"({ /*note*/ "a": 1, })", jw::e_read_flag::allow_comments_and_trailing_commas);
	CHECK(both.get<int>("a") == 1);
}

TEST_CASE("compact, 4-space, and 2-space output")
{
	const auto value = jw::object().set("a", 1);
	const std::string pretty = "{\n    \"a\": 1\n}";
	const std::string two_spaces = "{\n  \"a\": 1\n}";

	CHECK(value.dump() == "{\"a\":1}");
	CHECK(value.dump(false) == "{\"a\":1}");
	CHECK(value.dump(true) == pretty);
	CHECK(value.dump(jw::e_write_flag::compact) == "{\"a\":1}");
	CHECK(value.dump(jw::e_write_flag::pretty) == pretty);
	CHECK(value.dump(jw::e_write_flag::pretty_two_spaces) == two_spaces);
	CHECK(jw::stringify(value, true) == pretty);
	CHECK(jw::stringify(value, jw::e_write_flag::pretty_two_spaces) == two_spaces);
}

TEST_CASE("primitive conversions, range checks, and type errors")
{
	CHECK(jw::parse("true").get<bool>());
	CHECK(jw::parse("\"hi\"").get<std::string>() == "hi");
	CHECK(jw::parse("-5").get<int>() == -5);
	CHECK(jw::parse("1.5").get<double>() == doctest::Approx(1.5));
	CHECK(jw::to_value(std::string("ok")).get<std::string>() == "ok");

	const auto huge = jw::parse("18446744073709551615");
	CHECK(huge.get<uint64_t>() == UINT64_MAX);
	CHECK_THROWS_AS(huge.get<int64_t>(), std::out_of_range);
	CHECK_THROWS_AS(jw::parse("-1").get<unsigned>(), std::out_of_range);
	CHECK_THROWS_AS(jw::parse("1.5").get<int>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("\"hi\"").get<int>(), jw::type_error);
	CHECK_THROWS_AS(jw::to_value(std::numeric_limits<double>::quiet_NaN()), jw::error);
	CHECK_THROWS_AS(jw::to_value(std::numeric_limits<double>::infinity()), jw::error);
}

TEST_CASE("filesystem paths are native strings")
{
	const std::filesystem::path relative = std::filesystem::path("dir") / "file.txt";
	const auto encoded = jw::to_value(relative);
	CHECK(encoded.dump() == jw::to_value(relative.string()).dump());
	CHECK(jw::from_json<std::filesystem::path>(encoded) == relative);

	const std::filesystem::path empty;
	CHECK(jw::to_value(empty).dump() == R"("")");
	CHECK(jw::from_json<std::filesystem::path>(jw::to_value(empty)) == empty);

	CHECK_THROWS_AS(jw::parse("1").get<std::filesystem::path>(), jw::type_error);

	std::filesystem::path updated = relative;
	jw::override_from_json(updated, jw::to_value(std::filesystem::path("other.txt")));
	CHECK(updated == std::filesystem::path("other.txt"));

	CHECK(jw::schema::of<std::filesystem::path>().get<std::string>("type") == "string");
}

TEST_CASE("objects: replace, has_key, and operator[]")
{
	auto root = jw::parse(R"({"address":{"city":"Boston"},"nums":[10,20]})");

	CHECK(root.has_key("address"));
	CHECK_FALSE(root.has_key("missing"));
	CHECK_FALSE(root["nums"].has_key("city"));
	CHECK(root["address"]["city"].get<std::string>() == "Boston");
	CHECK(root["nums"][1].get<int>() == 20);

	root.set("address", 7);
	CHECK(root.size() == 2);
	CHECK(root.get<int>("address") == 7);

	CHECK_THROWS_AS(root.get<int>("missing"), jw::missing_key);
	CHECK_THROWS_AS(root["missing"], jw::missing_key);
	CHECK_THROWS_AS(root["nums"][5], std::out_of_range);
	CHECK_THROWS_AS(jw::array()["city"], jw::error);
	CHECK_THROWS_AS(jw::object()[0], jw::error);
}

TEST_CASE("try_get distinguishes a missing key from JSON null")
{
	const auto root = jw::parse(R"({"age":null,"name":"Ada"})");

	CHECK_FALSE(root.try_get<int>("missing").has_value());
	CHECK(root.try_get<std::string>("name").value() == "Ada");
	CHECK_THROWS_AS(root.try_get<int>("age"), jw::type_error);
	CHECK_FALSE(root.get<std::optional<int>>("age").has_value());
	CHECK_FALSE(root.get<std::optional<int>>("missing").has_value());
	CHECK_THROWS_AS(jw::array().try_get<int>("age"), jw::error);
}

TEST_CASE("arrays and vectors")
{
	auto values = jw::array();
	values.push(1).push(2);
	CHECK(values.size() == 2);
	CHECK(values.at<int>(0) == 1);
	CHECK_THROWS_AS(values.at<int>(2), std::out_of_range);

	const std::vector<int> numbers{3, 4};
	const auto encoded = jw::to_value(numbers);
	CHECK(encoded.get<std::vector<int>>() == numbers);
	CHECK_THROWS_AS(jw::object().get<std::vector<int>>(), jw::type_error);
}

TEST_CASE("std::set")
{
	const std::set<int> numbers{3, 1, 2};
	const auto encoded = jw::to_value(numbers);
	CHECK(encoded.dump() == "[1,2,3]");
	CHECK(encoded.get<std::set<int>>() == numbers);
	CHECK_THROWS_AS(jw::parse("[1,1]").get<std::set<int>>(), jw::type_error);
	CHECK_THROWS_AS(jw::object().get<std::set<int>>(), jw::type_error);

	const auto schema = jw::schema::of<std::set<int>>();
	CHECK(schema.get<std::string>("type") == "array");
	CHECK(schema["items"].get<std::string>("type") == "integer");
	CHECK(schema.get<bool>("uniqueItems"));
}

TEST_CASE("maps and vectors of pairs")
{
	const StringMap ordered{{"b", 2}, {"a", 1}};
	const auto map_value = jw::to_value(ordered);
	CHECK(map_value.dump() == R"({"a":1,"b":2})");
	CHECK(jw::from_json<StringMap>(map_value) == ordered);

	const StringPairs pairs{{"b", 2}, {"a", 1}};
	const auto pair_value = jw::to_value(pairs);
	CHECK(pair_value.dump() == R"({"b":2,"a":1})");
	CHECK(jw::from_json<StringPairs>(pair_value) == pairs);
	CHECK_THROWS_AS(jw::to_value(IntMap{{1, 2}}), jw::type_error);
	CHECK_THROWS_AS(jw::array().get<StringMap>(), jw::type_error);
}

TEST_CASE("std::array and C arrays")
{
	const TwoInts fixed{4, 5};
	const auto encoded = jw::to_value(fixed);
	CHECK(jw::from_json<TwoInts>(encoded) == fixed);
	CHECK_THROWS_AS(jw::parse("[1]").get<TwoInts>(), jw::type_error);

	const int raw[3] = {7, 8, 9};
	const auto array_value = jw::to_value(raw);
	int destination[3] = {};
	array_value.read_to(destination);
	CHECK(destination[0] == 7);
	CHECK(destination[1] == 8);
	CHECK(destination[2] == 9);

	int short_destination[2] = {};
	CHECK_THROWS_AS(array_value.read_to(short_destination), jw::type_error);
}

TEST_CASE("optional values are omitted from objects and become null in arrays")
{
	auto root = jw::object();
	root.set("keep", std::optional<int>{7});
	root.set("drop", std::optional<int>{});
	CHECK(root.has_key("keep"));
	CHECK(root.get<int>("keep") == 7);
	CHECK_FALSE(root.has_key("drop"));

	root.set("keep", std::optional<int>{});
	CHECK_FALSE(root.has_key("keep"));

	auto values = jw::array();
	values.push(std::optional<int>{});
	values.push(std::optional<int>{4});
	CHECK(values[0].is_null());
	CHECK_FALSE(values.at<std::optional<int>>(0).has_value());
	CHECK(values.at<std::optional<int>>(1).value() == 4);
}

TEST_CASE("nested structs registered with JW_JSON_OBJECT")
{
	const Resident original{"Ada", City{"London"}, {"math", "logic"}};
	const auto value = jw::to_value(original);
	const Resident copy = jw::from_json<Resident>(value);

	CHECK(copy.name == "Ada");
	REQUIRE(copy.city.has_value());
	CHECK(copy.city->name == "London");
	CHECK(copy.tags == std::vector<std::string>{"math", "logic"});

	const Resident without_city{"Bob", std::nullopt, {}};
	const std::string dumped = jw::to_value(without_city).dump();
	CHECK(dumped.find("city") == std::string::npos);

	const Resident read = jw::from_json<Resident>(jw::parse(dumped));
	CHECK(read.name == "Bob");
	CHECK_FALSE(read.city.has_value());
	CHECK(read.tags.empty());

	const auto null_city = jw::parse(R"({"name":"C","city":null,"tags":[]})");
	CHECK_FALSE(jw::from_json<Resident>(null_city).city.has_value());
	CHECK_THROWS_AS(jw::parse(R"({"tags":[]})").get<Resident>(), jw::missing_key);
}

TEST_CASE("enums registered with JW_JSON_ENUM read and write as strings or integers")
{
	CHECK(jw::to_value(Status::Ok).dump() == "\"Ok\"");
	CHECK(jw::parse("\"Ok\"").get<Status>() == Status::Ok);
	CHECK(jw::to_value(Status::Error).dump() == "\"Error\"");
	CHECK(jw::parse("0").get<Status>() == Status::Ok);
	CHECK(jw::parse("1").get<Status>() == Status::Error);
	CHECK(jw::parse("2").get<Status>() == Status::Hidden);
	CHECK(jw::to_value(Status::Hidden).dump() == "2");
	CHECK(jw::from_json<Status>(jw::to_value(Status::Hidden)) == Status::Hidden);
	CHECK(jw::parse("99").get<Status>() == static_cast<Status>(99));
	CHECK(jw::to_value(static_cast<Status>(99)).dump() == "99");
	CHECK(jw::parse("-1").get<Status>() == static_cast<Status>(-1));
	CHECK(jw::to_value(Color::Green).dump() == "\"Green\"");
	CHECK(jw::parse("\"Blue\"").get<Color>() == Color::Blue);
	CHECK(jw::parse("2").get<Color>() == Color::Blue);
	CHECK(jw::parse("5").get<Color>() == static_cast<Color>(5));
	CHECK(jw::to_value(Only::Yes).dump() == "\"Yes\"");
	CHECK(jw::parse("0").get<Only>() == Only::Yes);
	CHECK(jw::parse("\"E0\"").get<Many>() == Many::E0);
	CHECK(jw::parse("\"E31\"").get<Many>() == Many::E31);
	CHECK(jw::parse("31").get<Many>() == Many::E31);
	CHECK(jw::to_value(Many::E31).dump() == "\"E31\"");

	CHECK_THROWS_AS(jw::parse("\"Nope\"").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("1.0").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("1.5").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("true").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("null").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("{}").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("[]").get<Status>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("9223372036854775807").get<Status>(), std::out_of_range);

	const Task original{Status::Error, Status::Ok, {Color::Red, Color::Blue}};
	const auto value = jw::to_value(original);
	CHECK(value.dump() == R"({"status":"Error","note":"Ok","colors":["Red","Blue"]})");

	const Task copy = jw::from_json<Task>(value);
	CHECK(copy.status == Status::Error);
	REQUIRE(copy.note.has_value());
	CHECK(*copy.note == Status::Ok);
	CHECK(copy.colors == std::vector<Color>{Color::Red, Color::Blue});

	const Task without_note{Status::Ok, std::nullopt, {}};
	const std::string dumped = jw::to_value(without_note).dump();
	CHECK(dumped == R"({"status":"Ok","colors":[]})");

	const Task read = jw::from_json<Task>(jw::parse(dumped));
	CHECK(read.status == Status::Ok);
	CHECK_FALSE(read.note.has_value());
	CHECK(read.colors.empty());

	const auto null_note = jw::parse(R"({"status":"Ok","note":null,"colors":[]})");
	CHECK_FALSE(jw::from_json<Task>(null_note).note.has_value());

	const Task hidden{Status::Hidden, static_cast<Status>(99), {static_cast<Color>(5)}};
	CHECK(jw::to_value(hidden).dump() == R"({"status":2,"note":99,"colors":[5]})");
	const Task hidden_copy = jw::from_json<Task>(jw::parse(R"({"status":2,"note":99,"colors":[5]})"));
	CHECK(hidden_copy.status == Status::Hidden);
	REQUIRE(hidden_copy.note.has_value());
	CHECK(*hidden_copy.note == static_cast<Status>(99));
	CHECK(hidden_copy.colors == std::vector<Color>{static_cast<Color>(5)});
}

TEST_CASE("variants registered with JW_JSON_VARIANT_TAG discriminate by field value")
{
	const Shape circle{Circle{0.5}};
	const auto circle_value = jw::to_value(circle);
	CHECK(circle_value.get<std::string>("type") == "circle");
	CHECK(circle_value.get<double>("radius") == doctest::Approx(0.5));

	const Shape circle_copy = jw::from_json<Shape>(circle_value);
	REQUIRE(std::holds_alternative<Circle>(circle_copy));
	CHECK(std::get<Circle>(circle_copy).radius == doctest::Approx(0.5));

	const Shape from_text = jw::from_json<Shape>(jw::parse(R"({"type":"circle","radius":0.5})"));
	REQUIRE(std::holds_alternative<Circle>(from_text));
	CHECK(std::get<Circle>(from_text).radius == doctest::Approx(0.5));

	const Shape rect = jw::from_json<Shape>(jw::parse(R"({"type":"rect","w":2,"h":3})"));
	REQUIRE(std::holds_alternative<Rect>(rect));
	CHECK(std::get<Rect>(rect).w == doctest::Approx(2));
	CHECK(std::get<Rect>(rect).h == doctest::Approx(3));

	const auto rect_value = jw::to_value(Shape{Rect{2, 3}});
	CHECK(rect_value.get<std::string>("type") == "rect");
	CHECK(rect_value.get<double>("w") == doctest::Approx(2));
	CHECK(rect_value.get<double>("h") == doctest::Approx(3));
	const Shape rect_copy = jw::from_json<Shape>(rect_value);
	REQUIRE(std::holds_alternative<Rect>(rect_copy));
	CHECK(std::get<Rect>(rect_copy).w == doctest::Approx(2));

	const Drawing original{"badge", Circle{0.5}};
	const Drawing drawing = jw::from_json<Drawing>(jw::to_value(original));
	CHECK(drawing.name == "badge");
	REQUIRE(std::holds_alternative<Circle>(drawing.shape));
	CHECK(std::get<Circle>(drawing.shape).radius == doctest::Approx(0.5));

	CHECK_THROWS_AS(jw::parse("[]").get<Shape>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("{}").get<Shape>(), jw::missing_key);
	CHECK_THROWS_AS(jw::parse(R"({"type":1,"radius":0.5})").get<Shape>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"type":"triangle","radius":0.5})").get<Shape>(), jw::type_error);
	CHECK_THROWS_AS(jw::to_value(NumberOrCircle{4}), jw::type_error);

	const NumberOrCircle tagged_circle{Circle{1.5}};
	const auto tagged = jw::to_value(tagged_circle);
	CHECK(tagged.get<std::string>("type") == "circle");
	CHECK(std::get<Circle>(jw::from_json<NumberOrCircle>(tagged)).radius == doctest::Approx(1.5));

	const LoneShape lone = jw::from_json<LoneShape>(jw::parse(R"({"kind":"lone","n":1})"));
	CHECK(std::get<Lone>(lone).n == 1);
	CHECK(jw::to_value(lone).get<std::string>("kind") == "lone");
}

TEST_CASE("variants registered with JW_JSON_VARIANT_KEY discriminate by key presence")
{
	const ShapeKey circle{KeyCircle{0.5}};
	const auto circle_value = jw::to_value(circle);
	CHECK(circle_value.dump() == R"({"circle":{"radius":0.5}})");
	const ShapeKey circle_copy = jw::from_json<ShapeKey>(circle_value);
	REQUIRE(std::holds_alternative<KeyCircle>(circle_copy));
	CHECK(std::get<KeyCircle>(circle_copy).radius == doctest::Approx(0.5));

	const auto rect_value = jw::to_value(ShapeKey{KeyRect{2, 3}});
	const ShapeKey rect_copy = jw::from_json<ShapeKey>(rect_value);
	REQUIRE(std::holds_alternative<KeyRect>(rect_copy));
	CHECK(std::get<KeyRect>(rect_copy).w == doctest::Approx(2));
	CHECK(std::get<KeyRect>(rect_copy).h == doctest::Approx(3));
	CHECK(rect_value.size() == 1);
	CHECK(rect_value["rect"].get<double>("w") == doctest::Approx(2));

	CHECK(jw::to_value(Setting{7}).dump() == R"({"number":7})");
	CHECK(jw::to_value(Setting{std::string{"hi"}}).dump() == R"({"text":"hi"})");
	CHECK(std::get<int>(jw::parse(R"({"number":7})").get<Setting>()) == 7);
	CHECK(std::get<std::string>(jw::parse(R"({"text":"hi"})").get<Setting>()) == "hi");

	CHECK_THROWS_AS(jw::parse("1").get<Setting>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("{}").get<ShapeKey>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"circle":{"radius":1},"rect":{"w":2,"h":3}})").get<ShapeKey>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"nope":1})").get<Setting>(), jw::type_error);

	const Eight eight{std::array<int, 8>{1, 2, 3, 4, 5, 6, 7, 8}};
	const auto eight_value = jw::to_value(eight);
	CHECK(eight_value["h"].at<int>(7) == 8);
	CHECK(std::get<7>(jw::from_json<Eight>(eight_value))[7] == 8);
	CHECK(jw::to_value(Eight{std::array<int, 1>{9}}).dump() == R"({"a":[9]})");
}

TEST_CASE("parent tagged variants keep the discriminator on the parent object")
{
	const Figure circle{"badge", "circle", Circle{0.5}};
	CHECK(jw::to_value(circle).dump() == R"({"name":"badge","type":"circle","shape":{"radius":0.5}})");

	const Figure circle_copy = jw::from_json<Figure>(jw::parse(R"({"name":"badge","type":"circle","shape":{"radius":0.5}})"));
	CHECK(circle_copy.name == "badge");
	CHECK(circle_copy.type == "circle");
	REQUIRE(std::holds_alternative<Circle>(circle_copy.shape));
	CHECK(std::get<Circle>(circle_copy.shape).radius == doctest::Approx(0.5));

	const Figure rect{"box", "", Rect{2, 3}};
	const auto rect_value = jw::to_value(rect);
	CHECK(rect_value.get<std::string>("name") == "box");
	CHECK(rect_value.get<std::string>("type") == "rect");
	CHECK(rect_value["shape"].get<double>("w") == doctest::Approx(2));
	CHECK(rect_value["shape"].get<double>("h") == doctest::Approx(3));
	const Figure rect_copy = jw::from_json<Figure>(jw::to_value(Figure{"box", "rect", Rect{2, 3}}));
	CHECK(rect_copy.type == "rect");
	REQUIRE(std::holds_alternative<Rect>(rect_copy.shape));
	CHECK(std::get<Rect>(rect_copy.shape).w == doctest::Approx(2));
	CHECK(std::get<Rect>(rect_copy.shape).h == doctest::Approx(3));

	const Figure mismatch{"badge", "rect", Circle{0.5}};
	CHECK_THROWS_AS(jw::to_value(mismatch), jw::type_error);

	CHECK_THROWS_AS(jw::parse("[]").get<Figure>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"name":"badge","shape":{"radius":0.5}})").get<Figure>(), jw::missing_key);
	CHECK_THROWS_AS(jw::parse(R"({"name":"badge","type":"circle"})").get<Figure>(), jw::missing_key);
	CHECK_THROWS_AS(jw::parse(R"({"name":"badge","type":"triangle","shape":{"radius":0.5}})").get<Figure>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"name":"badge","type":1,"shape":{"radius":0.5}})").get<Figure>(), jw::type_error);

	const Badge badge{"pin", "circle", Circle{1.5}};
	CHECK(jw::to_value(badge).dump() == R"({"name":"pin","kind":"circle","shape":{"radius":1.5}})");
	const Badge badge_copy = jw::from_json<Badge>(jw::to_value(badge));
	CHECK(badge_copy.kind == "circle");
	REQUIRE(std::holds_alternative<Circle>(badge_copy.shape));

	const Drawing nested{"badge", Circle{0.5}};
	CHECK(jw::to_value(nested).dump() == R"({"name":"badge","shape":{"radius":0.5,"type":"circle"}})");
}

TEST_CASE("parent keyed variants flatten the variant key onto the parent object")
{
	const Preference number{"volume", 7};
	CHECK(jw::to_value(number).dump() == R"({"name":"volume","number":7})");
	const Preference number_copy = jw::from_json<Preference>(jw::parse(R"({"name":"volume","number":7})"));
	CHECK(number_copy.name == "volume");
	CHECK(std::get<int>(number_copy.setting) == 7);

	const Preference text{"label", std::string{"hi"}};
	CHECK(jw::to_value(text).dump() == R"({"name":"label","text":"hi"})");
	CHECK(std::get<std::string>(jw::from_json<Preference>(jw::to_value(text)).setting) == "hi");

	const Preference extra = jw::from_json<Preference>(jw::parse(R"({"name":"volume","number":7,"extra":true})"));
	CHECK(std::get<int>(extra.setting) == 7);

	CHECK_THROWS_AS(jw::parse("1").get<Preference>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"name":"volume"})").get<Preference>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"name":"volume","number":7,"text":"hi"})").get<Preference>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse(R"({"name":"volume","nope":1})").get<Preference>(), jw::type_error);

	const CollidingPreference colliding{"x", 1};
	CHECK_THROWS_AS(jw::to_value(colliding), jw::type_error);

	const LabeledPreference mixed{"badge", "circle", Circle{0.5}, 3};
	CHECK(jw::to_value(mixed).dump() == R"({"name":"badge","type":"circle","shape":{"radius":0.5},"number":3})");
	const LabeledPreference mixed_copy = jw::from_json<LabeledPreference>(jw::to_value(mixed));
	CHECK(mixed_copy.type == "circle");
	REQUIRE(std::holds_alternative<Circle>(mixed_copy.shape));
	CHECK(std::get<int>(mixed_copy.setting) == 3);
}

TEST_CASE("macros accept 32 elements")
{
	WideObject object{};
	object.f0 = 1;
	object.f31 = 32;
	const auto object_value = jw::to_value(object);
	CHECK(object_value.get<int>("f0") == 1);
	CHECK(object_value.get<int>("f31") == 32);
	const WideObject object_copy = jw::from_json<WideObject>(object_value);
	CHECK(object_copy.f0 == 1);
	CHECK(object_copy.f31 == 32);

	WideArray array{};
	array.f0 = 1;
	array.f31 = 32;
	const auto array_value = jw::to_value(array);
	CHECK(array_value.size() == 32);
	CHECK(array_value.at<int>(0) == 1);
	CHECK(array_value.at<int>(31) == 32);
	const WideArray array_copy = jw::from_json<WideArray>(array_value);
	CHECK(array_copy.f0 == 1);
	CHECK(array_copy.f31 == 32);

	WideDerived derived{};
	derived.base = 7;
	derived.f0 = 1;
	derived.f31 = 32;
	const auto derived_value = jw::to_value(derived);
	CHECK(derived_value.get<int>("base") == 7);
	CHECK(derived_value.get<int>("f0") == 1);
	CHECK(derived_value.get<int>("f31") == 32);
	const WideDerived derived_copy = jw::from_json<WideDerived>(derived_value);
	CHECK(derived_copy.base == 7);
	CHECK(derived_copy.f0 == 1);
	CHECK(derived_copy.f31 == 32);

	CHECK(jw::to_value(ThirtyTwo{std::array<int, 1>{9}}).dump() == R"({"a0":[9]})");
	std::array<int, 32> last{};
	last[31] = 32;
	const auto last_value = jw::to_value(ThirtyTwo{last});
	CHECK(last_value["a31"].at<int>(31) == 32);
	CHECK(std::get<31>(jw::from_json<ThirtyTwo>(last_value))[31] == 32);
}

TEST_CASE("json schema for built-in and container types")
{
	CHECK(jw::schema::of<std::string>().get<std::string>("type") == "string");
	CHECK(jw::schema::of<bool>().get<std::string>("type") == "boolean");
	CHECK(jw::schema::of<int>().get<std::string>("type") == "integer");
	CHECK(jw::schema::of<double>().get<std::string>("type") == "number");
	CHECK(jw::schema::of<std::nullptr_t>().get<std::string>("type") == "null");
	CHECK(jw::schema::of<jw::Value>().get<std::string>("$schema") == "https://json-schema.org/draft/2020-12/schema");
	CHECK_FALSE(jw::schema::of<jw::Value>().has_key("type"));

	const auto text = jw::schema::of<const char*>();
	CHECK(text["anyOf"][0].get<std::string>("type") == "string");
	CHECK(text["anyOf"][1].get<std::string>("type") == "null");
	CHECK_FALSE(text["anyOf"][0].has_key("$schema"));

	const auto values = jw::schema::of<std::vector<std::optional<int>>>();
	CHECK(values.get<std::string>("type") == "array");
	CHECK(values["items"]["anyOf"][0].get<std::string>("type") == "integer");
	CHECK(values["items"]["anyOf"][1].get<std::string>("type") == "null");

	const auto scores = jw::schema::of<TwoInts>();
	CHECK(scores.get<int>("minItems") == 2);
	CHECK(scores.get<int>("maxItems") == 2);
	CHECK(scores["items"].get<std::string>("type") == "integer");

	const auto raw = jw::schema::of<int[3]>();
	CHECK(raw.get<int>("minItems") == 3);
	CHECK(raw.get<int>("maxItems") == 3);

	const auto metadata = jw::schema::of<StringMap>();
	CHECK(metadata.get<std::string>("type") == "object");
	CHECK(metadata["additionalProperties"].get<std::string>("type") == "integer");
	CHECK(jw::schema::of<StringPairs>()["additionalProperties"].get<std::string>("type") == "integer");
}

TEST_CASE("json schema for structs, enums, and variants")
{
	const auto resident = jw::schema::of<Resident>();
	CHECK(resident.get<std::string>("$schema") == "https://json-schema.org/draft/2020-12/schema");
	CHECK(resident.get<std::string>("title") == "Resident");
	CHECK(resident.get<std::string>("type") == "object");
	CHECK_FALSE(resident.has_key("additionalProperties"));
	CHECK(resident["required"].size() == 2);
	CHECK(resident["required"].at<std::string>(0) == "name");
	CHECK(resident["required"].at<std::string>(1) == "tags");
	CHECK(resident["properties"]["name"].get<std::string>("type") == "string");
	CHECK(resident["properties"]["tags"].get<std::string>("type") == "array");
	CHECK(resident["properties"]["tags"]["items"].get<std::string>("type") == "string");

	const auto city = resident["properties"]["city"];
	CHECK(city["anyOf"].size() == 2);
	CHECK(city["anyOf"][0].get<std::string>("title") == "City");
	CHECK(city["anyOf"][0]["properties"]["name"].get<std::string>("type") == "string");
	CHECK(city["anyOf"][0]["required"].at<std::string>(0) == "name");
	CHECK(city["anyOf"][1].get<std::string>("type") == "null");
	CHECK_FALSE(city.has_key("$schema"));

	const auto status = jw::schema::of<Status>();
	CHECK(status.get<std::string>("title") == "Status");
	CHECK(status["anyOf"].size() == 2);
	CHECK(status["anyOf"][0].get<std::string>("type") == "string");
	CHECK(status["anyOf"][0]["enum"].size() == 2);
	CHECK(status["anyOf"][0]["enum"].at<std::string>(0) == "Ok");
	CHECK(status["anyOf"][0]["enum"].at<std::string>(1) == "Error");
	CHECK(status["anyOf"][1].get<std::string>("type") == "integer");

	const auto task = jw::schema::of<Task>();
	CHECK(task["properties"]["note"]["anyOf"][0]["anyOf"][0]["enum"].at<std::string>(0) == "Ok");
	CHECK(task["properties"]["colors"]["items"]["anyOf"][0]["enum"].at<std::string>(2) == "Blue");
	CHECK(task["required"].size() == 2);

	const auto shape = jw::schema::of<Shape>();
	CHECK(shape.get<std::string>("title") == "Shape");
	CHECK(shape["oneOf"].size() == 2);
	const auto circle = shape["oneOf"][0];
	CHECK(circle["properties"]["type"].get<std::string>("const") == "circle");
	CHECK(circle["properties"]["radius"].get<std::string>("type") == "number");
	CHECK(circle["required"].at<std::string>(0) == "radius");
	CHECK(circle["required"].at<std::string>(1) == "type");
	const auto rect = shape["oneOf"][1];
	CHECK(rect["properties"]["type"].get<std::string>("const") == "rect");
	CHECK(rect["required"].at<std::string>(2) == "type");

	const auto keyed = jw::schema::of<ShapeKey>();
	CHECK(keyed["oneOf"].size() == 2);
	CHECK(keyed["oneOf"][0].get<std::string>("type") == "object");
	CHECK(keyed["oneOf"][0]["required"].at<std::string>(0) == "circle");
	CHECK(keyed["oneOf"][0].get<bool>("additionalProperties") == false);
	CHECK(keyed["oneOf"][0]["properties"]["circle"].get<std::string>("title") == "KeyCircle");
	CHECK(keyed["oneOf"][1]["required"].at<std::string>(0) == "rect");

	const auto setting = jw::schema::of<Setting>();
	CHECK(setting["oneOf"][0]["properties"]["number"].get<std::string>("type") == "integer");
	CHECK(setting["oneOf"][1]["properties"]["text"].get<std::string>("type") == "string");
	CHECK(setting["oneOf"][1].get<bool>("additionalProperties") == false);

	CHECK_THROWS_AS(jw::schema::of<NumberOrCircle>(), jw::type_error);

	const auto figure = jw::schema::of<Figure>();
	CHECK(figure.get<std::string>("title") == "Figure");
	CHECK(figure["oneOf"].size() == 2);
	CHECK(figure["oneOf"][0]["properties"]["name"].get<std::string>("type") == "string");
	CHECK(figure["oneOf"][0]["properties"]["type"].get<std::string>("const") == "circle");
	CHECK(figure["oneOf"][0]["properties"]["shape"].get<std::string>("title") == "Circle");
	CHECK(figure["oneOf"][0]["properties"]["shape"]["properties"]["radius"].get<std::string>("type") == "number");
	CHECK_FALSE(figure["oneOf"][0]["properties"]["shape"]["properties"].has_key("type"));
	CHECK(figure["oneOf"][0]["required"].at<std::string>(0) == "name");
	CHECK(figure["oneOf"][0]["required"].at<std::string>(1) == "type");
	CHECK(figure["oneOf"][0]["required"].at<std::string>(2) == "shape");
	CHECK(figure["oneOf"][1]["properties"]["type"].get<std::string>("const") == "rect");
	CHECK(figure["oneOf"][1]["properties"]["shape"].get<std::string>("title") == "Rect");

	const auto preference = jw::schema::of<Preference>();
	CHECK(preference.get<std::string>("title") == "Preference");
	CHECK(preference["oneOf"].size() == 2);
	CHECK(preference["oneOf"][0]["properties"]["name"].get<std::string>("type") == "string");
	CHECK(preference["oneOf"][0]["properties"]["number"].get<std::string>("type") == "integer");
	CHECK_FALSE(preference["oneOf"][0]["properties"].has_key("setting"));
	CHECK(preference["oneOf"][0]["required"].at<std::string>(0) == "name");
	CHECK(preference["oneOf"][0]["required"].at<std::string>(1) == "number");
	CHECK(preference["oneOf"][1]["properties"]["text"].get<std::string>("type") == "string");
	CHECK(preference["oneOf"][1]["required"].at<std::string>(1) == "text");

	const auto bare = jw::schema::of<BareSchema>();
	CHECK_FALSE(bare.has_key("title"));
	CHECK(bare["properties"]["n"].get<std::string>("type") == "integer");
	CHECK(bare["required"].at<std::string>(0) == "n");
	CHECK(jw::schema::of<BareSchema>()["properties"].has_key("n"));
}

TEST_CASE("json schema for custom converters and recursive types")
{
	const auto point = jw::schema::of<SchemaPoint>();
	CHECK(point.get<std::string>("type") == "array");
	CHECK(point["items"].get<std::string>("type") == "integer");
	CHECK_FALSE(point["items"].has_key("$schema"));
	CHECK(point.get<int>("minItems") == 2);
	CHECK(point.get<int>("maxItems") == 2);

	const auto marker = jw::schema::of<SchemaMarker>();
	CHECK(marker.get<std::string>("title") == "SchemaMarker");
	CHECK(marker["properties"]["position"].get<int>("minItems") == 2);
	CHECK_FALSE(marker["properties"]["position"].has_key("$schema"));
	CHECK(marker["required"].at<std::string>(1) == "position");

	const auto node = jw::schema::of<Node>();
	CHECK(node.get<std::string>("title") == "Node");
	CHECK(node["properties"]["children"].get<std::string>("type") == "array");
	CHECK(node["properties"]["children"]["items"].get<std::string>("$ref") == "#/$defs/Node");
	CHECK(node["$defs"]["Node"].get<std::string>("title") == "Node");
	CHECK(node["$defs"]["Node"]["properties"]["children"]["items"].get<std::string>("$ref") == "#/$defs/Node");
	CHECK(node["required"].at<std::string>(0) == "name");
	CHECK(node["required"].at<std::string>(1) == "children");

	const auto again = jw::schema::of<Node>();
	CHECK(again["properties"].has_key("name"));
	CHECK(again.has_key("$defs"));

	CHECK_THROWS_AS(jw::schema::of<Loop>(), jw::type_error);
	CHECK(jw::schema::of<City>().get<std::string>("title") == "City");
}

TEST_CASE("json schema helpers")
{
	CHECK(jw::Value(jw::schema::string()).get<std::string>("type") == "string");
	CHECK(jw::Value(jw::schema::boolean()).get<std::string>("type") == "boolean");
	CHECK(jw::Value(jw::schema::integer()).get<std::string>("type") == "integer");
	CHECK(jw::Value(jw::schema::number()).get<std::string>("type") == "number");
	CHECK(jw::Value(jw::schema::null()).get<std::string>("type") == "null");
	CHECK_FALSE(jw::Value(jw::schema::any()).has_key("type"));

	const jw::Value open = jw::schema::array(jw::schema::string());
	CHECK(open.get<std::string>("type") == "array");
	CHECK(open["items"].get<std::string>("type") == "string");
	CHECK_FALSE(open.has_key("minItems"));
	CHECK_FALSE(open.has_key("maxItems"));

	const jw::Value minimum = jw::schema::array(jw::schema::string(), 1);
	CHECK(minimum.get<int>("minItems") == 1);
	CHECK_FALSE(minimum.has_key("maxItems"));

	const jw::Value bounded = jw::schema::array(jw::schema::integer(), 2, 4);
	CHECK(bounded.get<int>("minItems") == 2);
	CHECK(bounded.get<int>("maxItems") == 4);

	const jw::Value maximum = jw::schema::array(jw::schema::string(), std::nullopt, 4);
	CHECK_FALSE(maximum.has_key("minItems"));
	CHECK(maximum.get<int>("maxItems") == 4);

	const jw::Value object = jw::schema::object({
		jw::schema::required("name", jw::schema::string()),
		jw::schema::optional("nickname", jw::schema::nullable(jw::schema::string())),
	});
	CHECK(object["properties"].has_key("name"));
	CHECK(object["properties"].has_key("nickname"));
	CHECK(object["required"].size() == 1);
	CHECK(object["required"].at<std::string>(0) == "name");
	CHECK(object["properties"]["nickname"]["anyOf"][0].get<std::string>("type") == "string");
	CHECK(object["properties"]["nickname"]["anyOf"][1].get<std::string>("type") == "null");

	const jw::Value absent = jw::schema::object({jw::schema::optional("nickname", jw::schema::string())});
	CHECK_FALSE(absent.has_key("required"));

	CHECK(jw::Value(jw::schema::map(jw::schema::integer()))["additionalProperties"].get<std::string>("type") == "integer");

	const jw::Value names = jw::schema::enumeration({"Admin", "Member"});
	CHECK(names.get<std::string>("type") == "string");
	CHECK(names["enum"].at<std::string>(0) == "Admin");
	CHECK(names["enum"].at<std::string>(1) == "Member");

	CHECK(jw::Value(jw::schema::any_of({jw::schema::string(), jw::schema::integer()}))["anyOf"].size() == 2);
	CHECK(jw::Value(jw::schema::one_of({jw::schema::string(), jw::schema::integer()}))["oneOf"].size() == 2);
	CHECK(jw::Value(jw::schema::all_of({jw::schema::string(), jw::schema::integer()}))["allOf"].size() == 2);
	CHECK(jw::Value(jw::schema::nullable(jw::schema::integer()))["anyOf"][1].get<std::string>("type") == "null");

	CHECK(jw::Value(jw::schema::ref("Node")).get<std::string>("$ref") == "#/$defs/Node");
	CHECK(jw::Value(jw::schema::ref("Node", nullptr)).get<std::string>("$ref") == "#/$defs/Node");
	CHECK(jw::Value(jw::schema::ref("Node", "")).get<std::string>("$ref") == "#/$defs/Node");
	CHECK(jw::Value(jw::schema::ref("a/b")).get<std::string>("$ref") == "#/$defs/a~1b");
	CHECK(jw::Value(jw::schema::ref("a~b")).get<std::string>("$ref") == "#/$defs/a~0b");
	CHECK(jw::Value(jw::schema::ref("City", "city.json")).get<std::string>("$ref") == "city.json#/$defs/City");
	CHECK(jw::Value(jw::schema::ref("a/b", "https://example.com/schema.json")).get<std::string>("$ref")
		== "https://example.com/schema.json#/$defs/a~1b");
	CHECK(jw::Value(jw::schema::ref("a~b", "dir/tree.json")).get<std::string>("$ref") == "dir/tree.json#/$defs/a~0b");

	const auto unchanged = jw::schema::defs(jw::schema::string(), {});
	CHECK_FALSE(unchanged.has_key("$defs"));

	const auto tree = jw::schema::defs(jw::schema::array(jw::schema::ref("Node")),
		{
			{"Node", jw::schema::string()},
			{"Leaf", jw::schema::integer()},
		});
	CHECK(tree["items"].get<std::string>("$ref") == "#/$defs/Node");
	CHECK(tree["$defs"]["Node"].get<std::string>("type") == "string");
	CHECK(tree["$defs"]["Leaf"].get<std::string>("type") == "integer");
	const auto defs_text = tree["$defs"].dump();
	CHECK(defs_text.find("\"Node\"") < defs_text.find("\"Leaf\""));

	CHECK_THROWS_AS(jw::schema::defs(jw::array(), {{"A", jw::schema::string()}}), jw::type_error);
}

TEST_CASE("json schema option builders")
{
	const jw::Value score = jw::schema::integer().minimum(0).maximum(5);
	CHECK(score.get<std::string>("type") == "integer");
	CHECK(score.get<int>("minimum") == 0);
	CHECK(score.get<int>("maximum") == 5);

	const jw::Value age = jw::schema::integer()
		.minimum(18)
		.maximum(99)
		.title("Age")
		.description("Years")
		.default_value(30);
	CHECK(age.get<int>("minimum") == 18);
	CHECK(age.get<int>("maximum") == 99);
	CHECK(age.get<std::string>("title") == "Age");
	CHECK(age.get<std::string>("description") == "Years");
	CHECK(age.get<int>("default") == 30);

	const jw::Value exclusive = jw::schema::integer().exclusive_minimum(0).exclusive_maximum(10).multiple_of(2);
	CHECK(exclusive.get<int>("exclusiveMinimum") == 0);
	CHECK(exclusive.get<int>("exclusiveMaximum") == 10);
	CHECK(exclusive.get<int>("multipleOf") == 2);

	const jw::Value constant = jw::schema::integer().constant(7);
	CHECK(constant.get<int>("const") == 7);

	const jw::Value step = jw::schema::number().exclusive_minimum(0).multiple_of(0.5).minimum(0.5).maximum(4);
	CHECK(step.get<std::string>("type") == "number");
	CHECK(step.get<double>("exclusiveMinimum") == doctest::Approx(0));
	CHECK(step.get<double>("multipleOf") == doctest::Approx(0.5));
	CHECK(step.get<double>("minimum") == doctest::Approx(0.5));
	CHECK(step.get<double>("maximum") == doctest::Approx(4));

	const jw::Value name = jw::schema::string().min_length(1).max_length(32).pattern("^[A-Za-z]+$");
	CHECK(name.get<int>("minLength") == 1);
	CHECK(name.get<int>("maxLength") == 32);
	CHECK(name.get<std::string>("pattern") == "^[A-Za-z]+$");

	const jw::Value flag = jw::schema::boolean().default_value(false).title("Flag");
	CHECK(flag.get<std::string>("type") == "boolean");
	CHECK_FALSE(flag.get<bool>("default"));
	CHECK(flag.get<std::string>("title") == "Flag");

	const jw::Value role = jw::schema::enumeration({"Admin", "Member"}).title("Role").min_length(1);
	CHECK(role.get<std::string>("title") == "Role");
	CHECK(role.get<int>("minLength") == 1);
	CHECK(role["enum"].at<std::string>(0) == "Admin");

	const jw::Value tags = jw::schema::array(jw::schema::string()).min_items(1).max_items(5).unique_items(true);
	CHECK(tags.get<int>("minItems") == 1);
	CHECK(tags.get<int>("maxItems") == 5);
	CHECK(tags.get<bool>("uniqueItems"));

	const jw::Value pair = jw::schema::array(jw::schema::integer(), 2, 2).title("Point");
	CHECK(pair.get<int>("minItems") == 2);
	CHECK(pair.get<int>("maxItems") == 2);
	CHECK(pair.get<std::string>("title") == "Point");

	const jw::Value user = jw::schema::object({
		jw::schema::required("name", jw::schema::string().min_length(1)),
		jw::schema::optional("nickname", jw::schema::nullable(jw::schema::string().max_length(16))),
	}).additional_properties(false).min_properties(1);
	CHECK(user["properties"]["name"].get<int>("minLength") == 1);
	CHECK(user["properties"]["nickname"]["anyOf"][0].get<int>("maxLength") == 16);
	CHECK_FALSE(user.get<bool>("additionalProperties"));
	CHECK(user.get<int>("minProperties") == 1);

	const jw::Value counts = jw::schema::map(jw::schema::integer()).max_properties(8).min_properties(1);
	CHECK(counts["additionalProperties"].get<std::string>("type") == "integer");
	CHECK(counts.get<int>("maxProperties") == 8);
	CHECK(counts.get<int>("minProperties") == 1);

	const jw::Value extra = jw::schema::object({
		jw::schema::required("name", jw::schema::string()),
	}).additional_properties(jw::schema::integer());
	CHECK(extra["additionalProperties"].get<std::string>("type") == "integer");

	const jw::Value id = jw::schema::any_of({jw::schema::integer(), jw::schema::string()}).title("Id");
	CHECK(id.get<std::string>("title") == "Id");
	CHECK(id["anyOf"].size() == 2);

	const jw::Value node = jw::schema::ref("Node").description("Child node");
	CHECK(node.get<std::string>("$ref") == "#/$defs/Node");
	CHECK(node.get<std::string>("description") == "Child node");

	const jw::Value empty = jw::schema::null().description("No value");
	CHECK(empty.get<std::string>("type") == "null");
	CHECK(empty.get<std::string>("description") == "No value");

	const jw::Value anything = jw::schema::any().title("Any");
	CHECK(anything.get<std::string>("title") == "Any");

	jw::Value encoded = jw::object();
	encoded.set("score", jw::schema::integer().minimum(0).maximum(5));
	CHECK(encoded["score"].get<int>("minimum") == 0);
	CHECK(encoded["score"].get<int>("maximum") == 5);
}

TEST_CASE("optional_of leaves object properties out of required")
{
	const auto resident = jw::schema::optional_of<Resident>();
	CHECK(resident.get<std::string>("$schema") == "https://json-schema.org/draft/2020-12/schema");
	CHECK(resident.get<std::string>("title") == "Resident");
	CHECK(resident["properties"]["name"].get<std::string>("type") == "string");
	CHECK(resident["properties"]["tags"]["items"].get<std::string>("type") == "string");
	CHECK_FALSE(resident.has_key("required"));
	CHECK(resident["properties"]["city"]["anyOf"].size() == 2);
	CHECK(resident["properties"]["city"]["anyOf"][0].get<std::string>("title") == "City");
	CHECK(resident["properties"]["city"]["anyOf"][0]["properties"]["name"].get<std::string>("type") == "string");
	CHECK_FALSE(resident["properties"]["city"]["anyOf"][0].has_key("required"));
	CHECK(resident["properties"]["city"]["anyOf"][1].get<std::string>("type") == "null");
	CHECK_FALSE(resident["properties"]["city"].has_key("$schema"));

	const auto full = jw::schema::of<Resident>();
	CHECK(full["required"].size() == 2);
	CHECK(full["required"].at<std::string>(0) == "name");
	CHECK(full["required"].at<std::string>(1) == "tags");
	CHECK(full["properties"]["city"]["anyOf"][0]["required"].at<std::string>(0) == "name");

	const auto labeled = jw::schema::optional_of<LabeledAddress>();
	CHECK(labeled["properties"].has_key("city"));
	CHECK(labeled["properties"].has_key("zip"));
	CHECK(labeled["properties"].has_key("label"));
	CHECK_FALSE(labeled.has_key("required"));

	const auto shape = jw::schema::optional_of<Shape>();
	CHECK(shape["oneOf"][0]["required"].size() == 1);
	CHECK(shape["oneOf"][0]["required"].at<std::string>(0) == "type");
	CHECK(shape["oneOf"][0]["properties"]["radius"].get<std::string>("type") == "number");
	CHECK(shape["oneOf"][0]["properties"]["type"].get<std::string>("const") == "circle");
	CHECK(shape["oneOf"][1]["required"].size() == 1);
	CHECK(shape["oneOf"][1]["required"].at<std::string>(0) == "type");
	CHECK(shape["oneOf"][1]["properties"]["w"].get<std::string>("type") == "number");
	CHECK(shape["oneOf"][1]["properties"]["h"].get<std::string>("type") == "number");

	const auto keyed = jw::schema::optional_of<ShapeKey>();
	CHECK(keyed["oneOf"][0]["required"].at<std::string>(0) == "circle");
	CHECK(keyed["oneOf"][0].get<bool>("additionalProperties") == false);
	CHECK(keyed["oneOf"][0]["properties"]["circle"].get<std::string>("title") == "KeyCircle");
	CHECK_FALSE(keyed["oneOf"][0]["properties"]["circle"].has_key("required"));
	CHECK(keyed["oneOf"][1]["required"].at<std::string>(0) == "rect");
	CHECK_FALSE(keyed["oneOf"][1]["properties"]["rect"].has_key("required"));

	const auto setting = jw::schema::optional_of<Setting>();
	CHECK(setting["oneOf"][0]["required"].at<std::string>(0) == "number");
	CHECK(setting["oneOf"][0]["properties"]["number"].get<std::string>("type") == "integer");
	CHECK(setting["oneOf"][1]["required"].at<std::string>(0) == "text");
	CHECK(setting["oneOf"][1]["properties"]["text"].get<std::string>("type") == "string");

	const auto figure = jw::schema::optional_of<Figure>();
	CHECK(figure["oneOf"][0]["required"].size() == 2);
	CHECK(figure["oneOf"][0]["required"].at<std::string>(0) == "type");
	CHECK(figure["oneOf"][0]["required"].at<std::string>(1) == "shape");
	CHECK(figure["oneOf"][0]["properties"]["type"].get<std::string>("const") == "circle");
	CHECK(figure["oneOf"][1]["required"].at<std::string>(0) == "type");
	CHECK(figure["oneOf"][1]["required"].at<std::string>(1) == "shape");

	const auto preference = jw::schema::optional_of<Preference>();
	CHECK(preference["oneOf"][0]["required"].size() == 1);
	CHECK(preference["oneOf"][0]["required"].at<std::string>(0) == "number");
	CHECK_FALSE(preference["oneOf"][0]["properties"].has_key("setting"));
	CHECK(preference["oneOf"][1]["required"].at<std::string>(0) == "text");

	const auto point = jw::schema::optional_of<TuplePoint>();
	CHECK(point.get<int>("minItems") == 1);
	CHECK(point.get<int>("maxItems") == 3);
	CHECK(point["prefixItems"][0].get<std::string>("type") == "integer");

	const auto marker = jw::schema::optional_of<SchemaMarker>();
	CHECK_FALSE(marker.has_key("required"));
	CHECK(marker["properties"]["position"].get<int>("minItems") == 2);
	CHECK(marker["properties"]["position"].get<int>("maxItems") == 2);

	const auto node = jw::schema::optional_of<Node>();
	CHECK_FALSE(node.has_key("required"));
	CHECK(node["properties"]["children"]["items"].get<std::string>("$ref") == "#/$defs/Node");
	CHECK_FALSE(node["$defs"]["Node"].has_key("required"));
	CHECK(node["$defs"]["Node"]["properties"]["children"]["items"].get<std::string>("$ref") == "#/$defs/Node");

	const jw::Value restored = jw::schema::object({
		jw::schema::required("name", jw::schema::string()),
	});
	CHECK(restored["required"].size() == 1);
	CHECK(restored["required"].at<std::string>(0) == "name");
}

TEST_CASE("tuples registered with JW_JSON_ARRAY")
{
	const TuplePoint only_x{1, std::nullopt, std::nullopt};
	CHECK(jw::to_value(only_x).dump() == "[1]");
	const TuplePoint read_x = jw::from_json<TuplePoint>(jw::parse("[1]"));
	CHECK(read_x.x == 1);
	CHECK_FALSE(read_x.y.has_value());
	CHECK_FALSE(read_x.z.has_value());

	const TuplePoint xy{1, 2, std::nullopt};
	CHECK(jw::to_value(xy).dump() == "[1,2]");
	const TuplePoint read_xy = jw::from_json<TuplePoint>(jw::parse("[1,2]"));
	CHECK(read_xy.x == 1);
	REQUIRE(read_xy.y.has_value());
	CHECK(*read_xy.y == 2);
	CHECK_FALSE(read_xy.z.has_value());

	const TuplePoint full{1, 2, 3};
	CHECK(jw::to_value(full).dump() == "[1,2,3]");
	const TuplePoint read_full = jw::from_json<TuplePoint>(jw::parse("[1,2,3]"));
	CHECK(read_full.x == 1);
	REQUIRE(read_full.y.has_value());
	CHECK(*read_full.y == 2);
	REQUIRE(read_full.z.has_value());
	CHECK(*read_full.z == 3);

	const TuplePoint hole{1, std::nullopt, 3};
	CHECK(jw::to_value(hole).dump() == "[1,null,3]");
	const TuplePoint read_hole = jw::from_json<TuplePoint>(jw::parse("[1,null,3]"));
	CHECK(read_hole.x == 1);
	CHECK_FALSE(read_hole.y.has_value());
	REQUIRE(read_hole.z.has_value());
	CHECK(*read_hole.z == 3);

	const TailRequired tail{std::nullopt, 5};
	CHECK(jw::to_value(tail).dump() == "[null,5]");
	const TailRequired read_tail = jw::from_json<TailRequired>(jw::parse("[null,5]"));
	CHECK_FALSE(read_tail.a.has_value());
	CHECK(read_tail.b == 5);
	CHECK(jw::schema::of<TailRequired>().get<int>("minItems") == 2);
	CHECK_THROWS_AS(jw::parse("[5]").get<TailRequired>(), jw::type_error);

	const AllOptional empty{std::nullopt, std::nullopt};
	CHECK(jw::to_value(empty).dump() == "[]");
	const AllOptional read_empty = jw::from_json<AllOptional>(jw::parse("[]"));
	CHECK_FALSE(read_empty.a.has_value());
	CHECK_FALSE(read_empty.b.has_value());
	const AllOptional hole_then_value{std::nullopt, 2};
	CHECK(jw::to_value(hole_then_value).dump() == "[null,2]");
	CHECK(jw::schema::of<AllOptional>().get<int>("minItems") == 0);
	CHECK(jw::schema::of<AllOptional>().get<int>("maxItems") == 2);

	CHECK_THROWS_AS(jw::parse("[]").get<TuplePoint>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("[1,2,3,4]").get<TuplePoint>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("{}").get<TuplePoint>(), jw::type_error);
	CHECK_THROWS_AS(jw::parse("[null]").get<TuplePoint>(), jw::type_error);

	const auto schema = jw::schema::of<TuplePoint>();
	CHECK(schema.get<std::string>("title") == "TuplePoint");
	CHECK(schema.get<std::string>("type") == "array");
	CHECK(schema["prefixItems"].size() == 3);
	CHECK(schema["prefixItems"][0].get<std::string>("description") == "x");
	CHECK(schema["prefixItems"][0].get<std::string>("type") == "integer");
	CHECK(schema["prefixItems"][1].get<std::string>("description") == "y");
	CHECK(schema["prefixItems"][1]["anyOf"][0].get<std::string>("type") == "integer");
	CHECK(schema["prefixItems"][1]["anyOf"][1].get<std::string>("type") == "null");
	CHECK(schema["prefixItems"][2].get<std::string>("description") == "z");
	CHECK(schema["prefixItems"][2]["anyOf"][0].get<std::string>("type") == "integer");
	CHECK(schema.get<bool>("items") == false);
	CHECK(schema.get<int>("minItems") == 1);
	CHECK(schema.get<int>("maxItems") == 3);
	CHECK_FALSE(schema["prefixItems"][0].has_key("$schema"));

	const Placed placed{"origin", {1, 2, std::nullopt}};
	const auto placed_value = jw::to_value(placed);
	CHECK(placed_value.get<std::string>("name") == "origin");
	CHECK(placed_value["position"].dump() == "[1,2]");
	const Placed placed_copy = jw::from_json<Placed>(placed_value);
	CHECK(placed_copy.name == "origin");
	CHECK(placed_copy.position.x == 1);
	REQUIRE(placed_copy.position.y.has_value());
	CHECK(*placed_copy.position.y == 2);
	CHECK_FALSE(placed_copy.position.z.has_value());

	const auto placed_schema = jw::schema::of<Placed>();
	CHECK(placed_schema["properties"]["position"].get<std::string>("title") == "TuplePoint");
	CHECK(placed_schema["properties"]["position"]["prefixItems"][0].get<std::string>("description") == "x");
	CHECK(placed_schema["required"].at<std::string>(1) == "position");

	const auto chain = jw::schema::of<Chain>();
	CHECK(chain.get<std::string>("title") == "Chain");
	CHECK(chain["prefixItems"][1].get<std::string>("description") == "rest");
	CHECK(chain["prefixItems"][1]["items"].get<std::string>("$ref") == "#/$defs/Chain");
	CHECK(chain["$defs"]["Chain"].get<std::string>("title") == "Chain");
	CHECK(chain["$defs"]["Chain"]["prefixItems"][1]["items"].get<std::string>("$ref") == "#/$defs/Chain");
	CHECK(chain.get<int>("minItems") == 2);
	CHECK(chain.get<int>("maxItems") == 2);
}

TEST_CASE("objects registered with JW_JSON_OBJECT_DERIVED reuse base fields")
{
	const LabeledAddress original{{"Singapore", 123456}, "home"};
	CHECK(jw::to_value(original).dump() == R"({"city":"Singapore","zip":123456,"label":"home"})");

	const LabeledAddress copy = jw::from_json<LabeledAddress>(jw::to_value(original));
	CHECK(copy.city == "Singapore");
	CHECK(copy.zip == 123456);
	CHECK(copy.label == "home");

	const Address base{"Singapore", 123456};
	CHECK(jw::to_value(base).dump() == R"({"city":"Singapore","zip":123456})");
	const Address base_copy = jw::from_json<Address>(jw::parse(R"({"city":"Singapore","zip":123456})"));
	CHECK(base_copy.city == "Singapore");
	CHECK(base_copy.zip == 123456);

	const MarkedAddress marked{{{"Singapore", 123456}, "home"}, "pin"};
	CHECK(jw::to_value(marked).dump() == R"({"city":"Singapore","zip":123456,"label":"home","mark":"pin"})");
	const MarkedAddress marked_copy = jw::from_json<MarkedAddress>(jw::to_value(marked));
	CHECK(marked_copy.city == "Singapore");
	CHECK(marked_copy.label == "home");
	CHECK(marked_copy.mark == "pin");

	const PostalAddress postal{{"Singapore", 123456}};
	CHECK(jw::to_value(postal).dump() == jw::to_value(base).dump());
	const PostalAddress postal_copy = jw::from_json<PostalAddress>(jw::parse(R"({"city":"Singapore","zip":123456})"));
	CHECK(postal_copy.city == "Singapore");
	CHECK(postal_copy.zip == 123456);

	CHECK_THROWS_AS(jw::parse(R"({"zip":123456,"label":"home"})").get<LabeledAddress>(), jw::missing_key);

	const auto schema = jw::schema::of<LabeledAddress>();
	CHECK(schema.get<std::string>("title") == "LabeledAddress");
	const std::string properties = schema["properties"].dump();
	CHECK(properties.find("\"city\"") < properties.find("\"zip\""));
	CHECK(properties.find("\"zip\"") < properties.find("\"label\""));
	CHECK(schema["required"].size() == 3);
	CHECK(schema["required"].at<std::string>(0) == "city");
	CHECK(schema["required"].at<std::string>(1) == "zip");
	CHECK(schema["required"].at<std::string>(2) == "label");
	CHECK(jw::schema::of<Address>().get<std::string>("title") == "Address");
	CHECK(jw::schema::of<PostalAddress>().get<std::string>("title") == "PostalAddress");
}

TEST_CASE("arrays registered with JW_JSON_ARRAY_DERIVED reuse base positions")
{
	const WeightedPoint only_x{{1, std::nullopt, std::nullopt}, std::nullopt};
	const WeightedPoint with_y{{1, 2, std::nullopt}, std::nullopt};
	const WeightedPoint with_z{{1, std::nullopt, 3}, std::nullopt};
	const WeightedPoint with_w{{1, std::nullopt, std::nullopt}, 4};

	CHECK(jw::to_value(only_x).dump() == "[1]");
	CHECK(jw::to_value(with_y).dump() == "[1,2]");
	CHECK(jw::to_value(with_z).dump() == "[1,null,3]");
	CHECK(jw::to_value(with_w).dump() == "[1,null,null,4]");

	const WeightedPoint copy = jw::from_json<WeightedPoint>(jw::parse("[1,null,null,4]"));
	CHECK(copy.x == 1);
	CHECK_FALSE(copy.y.has_value());
	CHECK_FALSE(copy.z.has_value());
	REQUIRE(copy.w.has_value());
	CHECK(*copy.w == 4);

	const auto weighted = jw::schema::of<WeightedPoint>();
	CHECK(weighted.get<std::string>("title") == "WeightedPoint");
	CHECK(weighted["prefixItems"][0].get<std::string>("description") == "x");
	CHECK(weighted["prefixItems"][1].get<std::string>("description") == "y");
	CHECK(weighted["prefixItems"][2].get<std::string>("description") == "z");
	CHECK(weighted["prefixItems"][3].get<std::string>("description") == "w");
	CHECK(weighted.get<int>("minItems") == 1);
	CHECK(weighted.get<int>("maxItems") == 4);

	const LabeledPoint labeled{{1, std::nullopt, std::nullopt}, "home"};
	CHECK(jw::to_value(labeled).dump() == R"([1,null,null,"home"])");
	CHECK(jw::from_json<LabeledPoint>(jw::parse(R"([1,null,null,"home"])")).label == "home");
	CHECK_THROWS_AS(jw::parse("[1,null,null]").get<LabeledPoint>(), jw::type_error);

	const auto labeled_schema = jw::schema::of<LabeledPoint>();
	CHECK(labeled_schema.get<std::string>("title") == "LabeledPoint");
	CHECK(labeled_schema["prefixItems"][3].get<std::string>("description") == "label");
	CHECK(labeled_schema.get<int>("minItems") == 4);
	CHECK(labeled_schema.get<int>("maxItems") == 4);

	const MarkedPoint marked{{{1, std::nullopt, std::nullopt}, 4}, "home"};
	CHECK(jw::to_value(marked).dump() == R"([1,null,null,4,"home"])");
	const MarkedPoint marked_copy = jw::from_json<MarkedPoint>(jw::to_value(marked));
	CHECK(marked_copy.x == 1);
	REQUIRE(marked_copy.w.has_value());
	CHECK(*marked_copy.w == 4);
	CHECK(marked_copy.label == "home");
	CHECK_THROWS_AS(jw::parse("[1,null,null,4]").get<MarkedPoint>(), jw::type_error);

	const auto marked_schema = jw::schema::of<MarkedPoint>();
	CHECK(marked_schema["prefixItems"][0].get<std::string>("description") == "x");
	CHECK(marked_schema["prefixItems"][3].get<std::string>("description") == "w");
	CHECK(marked_schema["prefixItems"][4].get<std::string>("description") == "label");
	CHECK(marked_schema.get<int>("minItems") == 5);
	CHECK(marked_schema.get<int>("maxItems") == 5);

	const Point point{1, 2, std::nullopt};
	const SamePoint same{{1, 2, std::nullopt}};
	CHECK(jw::to_value(same).dump() == jw::to_value(point).dump());
	CHECK(jw::from_json<SamePoint>(jw::parse("[1]")).x == 1);
	CHECK(jw::schema::of<SamePoint>().get<std::string>("title") == "SamePoint");
	CHECK(jw::schema::of<SamePoint>().get<int>("minItems") == 1);
	CHECK(jw::schema::of<SamePoint>().get<int>("maxItems") == 3);
}

TEST_CASE("variants that inherit std::variant read and write through the base")
{
	const Place address{Address{"Singapore", 123456}};
	CHECK(jw::to_value(address).dump() == R"({"address":{"city":"Singapore","zip":123456}})");
	const Place address_copy = jw::from_json<Place>(jw::to_value(address));
	REQUIRE(std::holds_alternative<Address>(address_copy));
	CHECK(std::get<Address>(address_copy).city == "Singapore");
	CHECK(std::get<Address>(address_copy).zip == 123456);

	const Place point{Point{1, 2, std::nullopt}};
	CHECK(jw::to_value(point).dump() == R"({"point":[1,2]})");
	const Place point_copy = jw::from_json<Place>(jw::to_value(point));
	REQUIRE(std::holds_alternative<Point>(point_copy));
	CHECK(std::get<Point>(point_copy).x == 1);
	REQUIRE(std::get<Point>(point_copy).y.has_value());
	CHECK(*std::get<Point>(point_copy).y == 2);
	CHECK_FALSE(std::get<Point>(point_copy).z.has_value());

	const AddressKind labeled{LabeledAddress{{"Singapore", 123456}, "home"}};
	const AddressKindAlias labeled_alias{LabeledAddress{{"Singapore", 123456}, "home"}};
	CHECK(jw::to_value(labeled).dump() == jw::to_value(labeled_alias).dump());
	CHECK(jw::to_value(labeled).dump() == R"({"city":"Singapore","zip":123456,"label":"home","type":"labeled"})");
	const AddressKind labeled_copy = jw::from_json<AddressKind>(jw::to_value(labeled));
	REQUIRE(std::holds_alternative<LabeledAddress>(labeled_copy));
	CHECK(std::get<LabeledAddress>(labeled_copy).label == "home");

	const AddressKind plain{Address{"Singapore", 123456}};
	const AddressKindAlias plain_alias{Address{"Singapore", 123456}};
	CHECK(jw::to_value(plain).dump() == jw::to_value(plain_alias).dump());
	CHECK(jw::to_value(plain).get<std::string>("type") == "address");

	const auto place_schema = jw::schema::of<Place>();
	CHECK(place_schema.get<std::string>("title") == "Place");
	CHECK(place_schema["oneOf"].size() == 2);

	Repeat nested;
	nested.items.push_back(Item{std::string{"a"}});
	const Item loop{nested};
	const auto loop_value = jw::to_value(loop);
	CHECK(loop_value["repeat"]["items"][0].get<std::string>("text") == "a");
	const Item loop_copy = jw::from_json<Item>(loop_value);
	REQUIRE(std::holds_alternative<Repeat>(loop_copy));
	REQUIRE(std::get<Repeat>(loop_copy).items.size() == 1);
	REQUIRE(std::holds_alternative<std::string>(std::get<Repeat>(loop_copy).items[0]));
	CHECK(std::get<std::string>(std::get<Repeat>(loop_copy).items[0]) == "a");

	const auto item_schema = jw::schema::of<Item>();
	CHECK(item_schema.get<std::string>("title") == "Item");
	CHECK(item_schema["oneOf"][1]["properties"]["repeat"]["properties"]["items"]["items"].get<std::string>("$ref")
		== "#/$defs/Item");
	CHECK(item_schema["$defs"]["Item"].get<std::string>("title") == "Item");
}

TEST_CASE("yyjson pointers refer to the owned mutable document")
{
	const auto root = jw::object().set("a", 1);
	CHECK(root.mut_val() != nullptr);
	CHECK(root.mut_doc() != nullptr);
	CHECK(yyjson_mut_is_obj(root.mut_val()));
	CHECK(yyjson_mut_doc_get_root(root.mut_doc()) == root.mut_val());
}

template <class T> void check_override(const char* data, const char* patch, const char* result)
{
	T value = jw::from_json<T>(jw::parse(data));
	jw::override_from_json(value, jw::parse(patch));
	CHECK(jw::to_value(value).dump() == result);
}

template <class T, class Error> void check_override_throws(const char* data, const char* patch)
{
	T value = jw::from_json<T>(jw::parse(data));
	CHECK_THROWS_AS(jw::override_from_json(value, jw::parse(patch)), Error);
}

TEST_CASE("override_from_json merges existing values")
{
	check_override<Person>(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})",
		R"({"age":31,"home":{"city":"Tokyo"}})",
		R"({"name":"Ada","age":31,"home":{"city":"Tokyo","zip":1}})");
	check_override<Person>(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})",
		R"({"extra":true,"age":31})",
		R"({"name":"Ada","age":31,"home":{"city":"Singapore","zip":1}})");
	check_override<LabeledAddress>(R"({"city":"Singapore","zip":1,"label":"home"})",
		R"({"zip":9})",
		R"({"city":"Singapore","zip":9,"label":"home"})");

	check_override<Person>(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})",
		R"({"name":"Bea"})",
		R"({"name":"Bea","age":30,"home":{"city":"Singapore","zip":1}})");
	check_override<Person>(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})",
		R"({"home":null})",
		R"({"name":"Ada","age":30})");
	check_override<Person>(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})",
		R"({"home":{"zip":9}})",
		R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":9}})");
	check_override_throws<Person, jw::missing_key>(R"({"name":"Ada","age":30})", R"({"home":{"city":"Oslo"}})");
	check_override<Person>(R"({"name":"Ada","age":30})",
		R"({"home":{"city":"Oslo","zip":3}})",
		R"({"name":"Ada","age":30,"home":{"city":"Oslo","zip":3}})");

	check_override<std::vector<Address>>(R"([{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}])",
		R"([{"zip":9}])",
		R"([{"city":"Singapore","zip":9},{"city":"Tokyo","zip":2}])");
	check_override<std::vector<Address>>(R"([{"city":"Singapore","zip":1}])",
		R"([{"city":"Singapore"},{"city":"Oslo","zip":3}])",
		R"([{"city":"Singapore","zip":1},{"city":"Oslo","zip":3}])");
	check_override_throws<std::vector<Address>, jw::missing_key>(R"([{"city":"Singapore","zip":1}])",
		R"([{"city":"Singapore"},{"city":"Oslo"}])");
	check_override<std::vector<int>>("[10,20,30]", "[null,5]", "[5,30]");
	check_override<std::vector<int>>("[10,20]", "[null,null]", "[]");
	check_override<std::vector<int>>("[10,20]", "[10,20,null]", "[10,20]");
	check_override<std::vector<std::optional<int>>>("[1,2]", "[null]", "[2]");

	check_override<std::set<int>>("[1,2,3]", "[9]", "[2,3,9]");
	check_override<std::set<int>>("[1,2,3]", "[null,5]", "[3,5]");
	check_override<std::set<int>>("[1,2]", "[1,2,4]", "[1,2,4]");
	check_override_throws<std::set<int>, jw::type_error>("[1,2,3]", "[2]");
	check_override<std::set<int>>("[1,2,3]", R"({"$replace":true,"$value":[3,1]})", "[1,3]");
	check_override_throws<std::set<int>, jw::type_error>("[1,2]", R"({"$replace":true,"$value":[1,1]})");

	std::vector<bool> flags{true, false, true};
	jw::override_from_json(flags, jw::parse("[null,false]"));
	CHECK(flags.size() == 2);
	CHECK(flags[0] == false);
	CHECK(flags[1] == true);

	check_override<std::array<int, 3>>("[1,2,3]", "[9]", "[9,2,3]");
	check_override_throws<std::array<int, 2>, jw::type_error>("[1,2]", "[9,8,7]");
	check_override<std::array<std::optional<int>, 3>>("[1,2,3]", "[null,9]", "[null,9,3]");
	check_override_throws<std::array<int, 2>, jw::type_error>("[1,2]", "[null]");

	check_override<Spot>(R"([1,2,{"city":"Singapore","zip":1}])",
		"[9]",
		R"([9,2,{"city":"Singapore","zip":1}])");
	check_override<Spot>(R"([1,2,{"city":"Singapore","zip":1}])",
		"[1,null]",
		R"([1,null,{"city":"Singapore","zip":1}])");
	check_override_throws<Spot, jw::type_error>(R"([1,2,{"city":"Singapore","zip":1}])", "[null]");
	check_override_throws<Spot, jw::missing_key>("[1,null,null]", R"([1,null,{"city":"Oslo"}])");
	check_override<Spot>("[1,null,null]",
		R"([1,null,{"city":"Oslo","zip":3}])",
		R"([1,null,{"city":"Oslo","zip":3}])");

	using AddressMap = std::map<std::string, Address>;
	check_override<AddressMap>(R"({"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}})",
		R"({"home":{"zip":9}})",
		R"({"home":{"city":"Singapore","zip":9},"work":{"city":"Tokyo","zip":2}})");
	check_override<AddressMap>(R"({"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}})",
		R"({"other":{"city":"Oslo","zip":3}})",
		R"({"home":{"city":"Singapore","zip":1},"other":{"city":"Oslo","zip":3},"work":{"city":"Tokyo","zip":2}})");
	check_override_throws<AddressMap, jw::missing_key>(
		R"({"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}})", R"({"other":{"city":"Oslo"}})");
	check_override<AddressMap>(R"({"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}})",
		R"({"work":null})",
		R"({"home":{"city":"Singapore","zip":1}})");

	using AddressPairs = std::vector<std::pair<std::string, Address>>;
	check_override<AddressPairs>(R"({"b":{"city":"Singapore","zip":1},"a":{"city":"Tokyo","zip":2}})",
		R"({"b":{"zip":9},"a":null,"c":{"city":"Oslo","zip":3}})",
		R"({"b":{"city":"Singapore","zip":9},"c":{"city":"Oslo","zip":3}})");

	int age = 30;
	jw::override_from_json(age, jw::parse("31"));
	CHECK(age == 31);

	Status status = Status::Ok;
	jw::override_from_json(status, jw::parse(R"("Error")"));
	CHECK(status == Status::Error);

	jw::Value stored = jw::parse(R"({"a":1})");
	jw::override_from_json(stored, jw::parse(R"({"b":2})"));
	CHECK(stored.dump() == R"({"b":2})");

	Shape shape = jw::from_json<Shape>(jw::parse(R"({"type":"circle","radius":1.5})"));
	jw::override_from_json(shape, jw::parse(R"({"radius":2})"));
	REQUIRE(std::holds_alternative<Circle>(shape));
	CHECK(std::get<Circle>(shape).radius == doctest::Approx(2));
	shape = jw::from_json<Shape>(jw::parse(R"({"type":"circle","radius":1.5})"));
	CHECK_THROWS_AS(jw::override_from_json(shape, jw::parse(R"({"type":"rect","w":2})")), jw::missing_key);
	jw::override_from_json(shape, jw::parse(R"({"type":"rect","w":2,"h":3})"));
	REQUIRE(std::holds_alternative<Rect>(shape));
	CHECK(std::get<Rect>(shape).w == doctest::Approx(2));
	CHECK(std::get<Rect>(shape).h == doctest::Approx(3));

	ShapeKey keyed = jw::from_json<ShapeKey>(jw::parse(R"({"circle":{"radius":1.5}})"));
	jw::override_from_json(keyed, jw::parse(R"({"circle":{"radius":2}})"));
	REQUIRE(std::holds_alternative<KeyCircle>(keyed));
	CHECK(std::get<KeyCircle>(keyed).radius == doctest::Approx(2));
	keyed = jw::from_json<ShapeKey>(jw::parse(R"({"circle":{"radius":1.5}})"));
	CHECK_THROWS_AS(jw::override_from_json(keyed, jw::parse(R"({"rect":{"w":2}})")), jw::missing_key);
	jw::override_from_json(keyed, jw::parse(R"({"rect":{"w":2,"h":3}})"));
	REQUIRE(std::holds_alternative<KeyRect>(keyed));
	CHECK(std::get<KeyRect>(keyed).w == doctest::Approx(2));
	CHECK(std::get<KeyRect>(keyed).h == doctest::Approx(3));
	keyed = jw::from_json<ShapeKey>(jw::parse(R"({"circle":{"radius":1.5}})"));
	CHECK_THROWS_AS(
		jw::override_from_json(keyed, jw::parse(R"({"circle":{"radius":2},"rect":{"w":1,"h":1}})")), jw::type_error);

	Figure figure = jw::from_json<Figure>(jw::parse(R"({"name":"badge","type":"circle","shape":{"radius":1.5}})"));
	jw::override_from_json(figure, jw::parse(R"({"shape":{"radius":2}})"));
	CHECK(figure.name == "badge");
	CHECK(figure.type == "circle");
	REQUIRE(std::holds_alternative<Circle>(figure.shape));
	CHECK(std::get<Circle>(figure.shape).radius == doctest::Approx(2));
	jw::override_from_json(figure, jw::parse(R"({"name":"pin"})"));
	CHECK(figure.name == "pin");
	CHECK(std::get<Circle>(figure.shape).radius == doctest::Approx(2));
	CHECK_THROWS_AS(jw::override_from_json(figure, jw::parse(R"({"type":"rect","shape":{"w":2}})")), jw::missing_key);
	jw::override_from_json(figure, jw::parse(R"({"type":"rect","shape":{"w":2,"h":3}})"));
	CHECK(figure.type == "rect");
	REQUIRE(std::holds_alternative<Rect>(figure.shape));
	CHECK(std::get<Rect>(figure.shape).w == doctest::Approx(2));
	CHECK(std::get<Rect>(figure.shape).h == doctest::Approx(3));
	figure = jw::from_json<Figure>(jw::parse(R"({"name":"badge","type":"circle","shape":{"radius":1.5}})"));
	CHECK_THROWS_AS(jw::override_from_json(figure, jw::parse(R"({"type":"rect"})")), jw::missing_key);

	check_override<Preference>(R"({"name":"volume","number":1})",
		R"({"number":2})",
		R"({"name":"volume","number":2})");
	check_override<Preference>(R"({"name":"volume","number":1})",
		R"({"name":"level"})",
		R"({"name":"level","number":1})");
	check_override_throws<Preference, jw::type_error>(R"({"name":"volume","number":1})",
		R"({"text":"hi","number":2})");
	check_override<Preference>(R"({"name":"volume","number":1})",
		R"({"text":"hi"})",
		R"({"name":"volume","text":"hi"})");

	check_override<Address>(R"({"city":"Singapore","zip":1})",
		R"({"$replace":true,"city":"Tokyo","zip":9})",
		R"({"city":"Tokyo","zip":9})");
	check_override_throws<Address, jw::missing_key>(R"({"city":"Singapore","zip":1})",
		R"({"$replace":true,"city":"Tokyo"})");
	check_override<std::vector<Address>>(R"([{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}])",
		R"({"$replace":true,"$value":[{"city":"Oslo","zip":3}]})",
		R"([{"city":"Oslo","zip":3}])");
	check_override_throws<std::vector<Address>, jw::missing_key>(
		R"([{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}])", R"({"$replace":true})");
	check_override_throws<Address, jw::type_error>(R"({"city":"Singapore","zip":1})",
		R"({"$replace":false,"city":"Tokyo","zip":1})");

	check_override<SchemaPoint>("[1,2]", "[9]", "[9,2]");
	check_override<SchemaPoint>("[1,2]", R"({"$replace":true,"$value":[3,4]})", "[3,4]");
}

TEST_CASE("get_overridden_from_json returns a copy")
{
	const Person original
		= jw::from_json<Person>(jw::parse(R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})"));
	const Person merged = jw::get_overridden_from_json(original, jw::parse(R"({"age":31,"home":{"city":"Tokyo"}})"));
	CHECK(jw::to_value(merged).dump() == R"({"name":"Ada","age":31,"home":{"city":"Tokyo","zip":1}})");
	CHECK(jw::to_value(original).dump() == R"({"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}})");

	const Person bare = jw::from_json<Person>(jw::parse(R"({"name":"Ada","age":30})"));
	CHECK_THROWS_AS(jw::get_overridden_from_json(bare, jw::parse(R"({"home":{"city":"Oslo"}})")), jw::missing_key);
	CHECK(jw::to_value(bare).dump() == R"({"name":"Ada","age":30})");
}

TEST_CASE("types created with JW_JSON_CREATE_TYPE wrap the parsed type")
{
	Email email = std::string{"ada@example.com"};
	const std::string& email_text = email;
	CHECK(email_text == "ada@example.com");
	email = std::string{"bea@example.com"};
	CHECK(static_cast<const std::string&>(email) == "bea@example.com");

	CHECK(jw::to_value(email).dump() == R"("bea@example.com")");
	CHECK(static_cast<const std::string&>(jw::from_json<Email>(jw::parse(R"("cara@example.com")")))
		== "cara@example.com");
	CHECK_THROWS_AS(jw::from_json<Email>(jw::parse("1")), jw::type_error);

	jw::override_from_json(email, jw::parse(R"("dee@example.com")"));
	CHECK(static_cast<const std::string&>(email) == "dee@example.com");

	const auto email_schema = jw::schema::of<Email>();
	CHECK(email_schema.get<std::string>("$schema") == "https://json-schema.org/draft/2020-12/schema");
	CHECK(email_schema.get<std::string>("$ref") == "#/$defs/KnownEmail");

	const Mailbox mailbox = jw::from_json<Mailbox>(jw::parse(R"({"email":"ada@example.com"})"));
	CHECK(static_cast<const std::string&>(mailbox.email) == "ada@example.com");
	CHECK(jw::to_value(mailbox).dump() == R"({"email":"ada@example.com"})");
	CHECK(jw::schema::of<Mailbox>()["properties"]["email"].get<std::string>("$ref") == "#/$defs/KnownEmail");

	Age age = 30;
	const int& years = age;
	CHECK(years == 30);
	age = 41;
	CHECK(static_cast<const int&>(age) == 41);
	CHECK(jw::to_value(age).dump() == "41");
	CHECK(static_cast<const int&>(jw::from_json<Age>(jw::parse("22"))) == 22);
	CHECK_THROWS_AS(jw::from_json<Age>(jw::parse(R"("22")")), jw::type_error);
	jw::override_from_json(age, jw::parse("18"));
	CHECK(static_cast<const int&>(age) == 18);

	const auto age_schema = jw::schema::of<Age>();
	CHECK(age_schema.get<std::string>("type") == "integer");
	CHECK(age_schema.get<int>("minimum") == 18);
	CHECK(age_schema.get<int>("maximum") == 99);

	Tags tags = std::vector<std::string>{"cpp", "json"};
	const std::vector<std::string>& list = tags;
	CHECK(list.size() == 2);
	CHECK(list.at(0) == "cpp");
	tags = std::vector<std::string>{"wrap"};
	CHECK(jw::to_value(tags).dump() == R"(["wrap"])");
	const Tags parsed_tags = jw::from_json<Tags>(jw::parse(R"(["cpp","json"])"));
	CHECK(static_cast<const std::vector<std::string>&>(parsed_tags).at(1) == "json");
	CHECK_THROWS_AS(jw::from_json<Tags>(jw::parse(R"("cpp")")), jw::type_error);
	jw::override_from_json(tags, jw::parse(R"(["json"])"));
	CHECK(static_cast<const std::vector<std::string>&>(tags).at(0) == "json");

	const auto tags_schema = jw::schema::of<Tags>();
	CHECK(tags_schema.get<std::string>("type") == "array");
	CHECK(tags_schema["items"].get<std::string>("type") == "string");
	CHECK(tags_schema.get<int>("minItems") == 0);
	CHECK(tags_schema.get<int>("maxItems") == 5);
}
