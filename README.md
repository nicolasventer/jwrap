# jwrap

## Description

jwrap is a **C++ library** that lets you **read and write JSON** and convert between JSON and your own types. It wraps [yyjson](https://github.com/ibireme/yyjson) (version: 19th October 2026, commit: 556bf1c).

## Features

- Parse JSON text into a mutable `jw::Value`, build objects and arrays, and serialize them
- Typed `get`, `try_get`, `at`, and `set` / `push`, with exceptions for missing keys, type mismatches, and out-of-range numbers
- `std::optional`: a missing key or JSON null reads as `nullopt`, and an empty optional is omitted from an object
- `std::vector`, `std::array`, C arrays, `std::map`, and `std::vector<std::pair>`
- Struct fields registered with `JW_JSON_OBJECT` (up to 32 fields), `JW_JSON_OBJECT_DERIVED` to append a derived struct's fields after one public base, or a custom `jw::Converter`
- `jw::override_from_json` updates an existing value from the fields that are present. New keys, new vector elements, `$replace`, and a changed variant type use `from_json`
- Tuple fields registered with `JW_JSON_ARRAY` (up to 32 fields), or `JW_JSON_ARRAY_DERIVED` to append a derived tuple's positions after one public base. The minimum length runs through the last field that is not `std::optional`, and each position is labeled with `description`
- Enums registered with `JW_JSON_ENUM` (up to 32 enumerators), read and written as JSON strings
- `std::variant` registered with `JW_JSON_VARIANT_TAG` (a field value selects the alternative) or `JW_JSON_VARIANT_KEY` (a single key selects it), up to 32 alternatives. The type is a using-alias or a class that publicly inherits `std::variant`
- JSON Schema draft 2020-12 from those registrations through `jw::schema::of<T>()`, or from `Converter<T>::schema()`
- Optional parse flags for comments and trailing commas
- Compact output, 4-space pretty print, and 2-space pretty print
- Access to the underlying `yyjson_mut_val` and `yyjson_mut_doc`
- Fast and dependency-free (yyjson is included in the repo)

## Installation

1. Add the `jwrap` folder to your include path, or include it by its path from the project root.
2. Include [`jwrap.hpp`](jwrap/jwrap.hpp) where you use the library.
3. Compile [`yyjson.c`](jwrap/yyjson/yyjson.c) in **exactly one** translation unit. The example does that by including the `.c` file:

```cpp
#include "jwrap/jwrap.hpp"
#include "jwrap/yyjson/yyjson.c"
```

You can instead pass `jwrap/yyjson/yyjson.c` to the compiler and include only the header in your sources.

**Getting the code:** Clone this repo or download the `jwrap` folder via [this link](https://download-directory.github.io/?url=https%3A%2F%2Fgithub.com%2Fnicolasventer%2Fyyjson-wrap%2Ftree%2Fmain%2Fjwrap). The yyjson sources are included under `jwrap/yyjson/`; you can also fetch the latest from the [yyjson repo](https://github.com/ibireme/yyjson/tree/master/src) if needed.

### Requirements

- **C++17** or later
- No external dependencies (yyjson is vendored in the repository)

## Example

Build the example with `build.bat` or `./build.sh`.

Content of [example_macros.cpp](example_macros.cpp)

```cpp
#include "jwrap/jwrap.hpp"
#include "jwrap/yyjson/yyjson.c"
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Address
{
	std::string city;
	int zip;
};

JW_JSON_OBJECT(Address, city, zip)

enum class Role
{
	Admin,
	Member,
};

JW_JSON_ENUM(Role, Admin, Member)

struct Point
{
	int x;
	std::optional<int> y;
	std::optional<int> z;
};

JW_JSON_ARRAY(Point, x, y, z)

struct User
{
	std::string name;
	int age;
	Role role;
	std::vector<std::string> tags;
	Address address;
	Point position;
};

JW_JSON_OBJECT(User, name, age, role, tags, address, position)

int main()
{
	User original{"Alice", 30, Role::Member, {"cpp", "yyjson"}, {"Singapore", 123456}, {1, 2, std::nullopt}};

	// C++ struct -> JSON
	auto value = jw::to_value(original);
	std::string text = jw::stringify(value, true);

	std::cout << text << "\n\n";

	// JSON -> C++ struct
	auto parsed = jw::parse(text);
	User copy = jw::from_json<User>(parsed);

	std::cout << copy.name << '\n';
	std::cout << copy.age << '\n';
	std::cout << (copy.role == Role::Admin ? "Admin" : "Member") << '\n';
	std::cout << copy.address.city << '\n';
	std::cout << copy.tags.at(0) << '\n';
	std::cout << copy.position.x << '\n';
	std::cout << *copy.position.y << '\n';
	std::cout << (copy.position.z.has_value() ? "z set" : "z empty") << '\n';
}
```

**Output:**

```
{
    "name": "Alice",
    "age": 30,
    "role": "Member",
    "tags": [
        "cpp",
        "yyjson"
    ],
    "address": {
        "city": "Singapore",
        "zip": 123456
    },
    "position": [
        1,
        2
    ]
}

Alice
30
Member
Singapore
cpp
1
2
z empty
```

## Testing

Tests use [doctest](https://github.com/doctest/doctest) and live under `tests/`. From the project root:

```bat
tests\exec_test.bat
```

This compiles `tests/testMain.cpp` and runs the resulting executable. A coverage script is also available at `tests/exec_cov.bat`.

## Usage

### Reading JSON

```cpp
jw::Value root = jw::parse(jsonString);

std::string name = root.get<std::string>("name");
int age = root["age"].get<int>();
std::vector<std::string> hobbies = root.get<std::vector<std::string>>("hobbies");

if (root.has_key("address")) {
    std::string city = root["address"]["city"].get<std::string>();
}

// nullopt when the key is absent. A present null or a wrong type still throws.
std::optional<int> maybeAge = root.try_get<int>("age");

// nullopt when the key is absent or the value is JSON null.
std::optional<int> score = root.get<std::optional<int>>("score");
```

Parse comments and trailing commas with `jw::e_read_flag`:

```cpp
jw::Value relaxed = jw::parse(
    text, jw::e_read_flag::allow_comments_and_trailing_commas);
```

`e_read_flag` also has `allow_comments` and `allow_trailing_commas`.

### Writing JSON

```cpp
jw::Value root = jw::object();
root.set("name", "Alice").set("age", 25);

jw::Value hobbies = jw::array();
hobbies.push("reading").push("coding");
root.set("hobbies", hobbies);

// An empty optional removes the key. A present one writes the value.
root.set("score", std::optional<int>{7});
root.set("nickname", std::optional<std::string>{});

std::string compact = root.dump();
std::string pretty = root.dump(true); // 4 spaces
std::string twoSpaces = root.dump(jw::e_write_flag::pretty_two_spaces);
```

`jw::stringify` is the same as `dump`. `set` replaces an existing key.

### Containers

```cpp
std::map<std::string, int> metadata{{"level", 2}};
root.set("metadata", metadata);

std::vector<std::pair<std::string, int>> ordered{{"b", 2}, {"a", 1}};
root.set("ordered", ordered);

std::array<int, 3> scores{1, 2, 3};
root.set("scores", scores);

int raw[3] = {4, 5, 6};
root.set("raw", raw);
int destination[3] = {};
root["raw"].read_to(destination);
```

Object keys must encode as JSON strings. A `std::map` is ordered by key. A `std::vector<std::pair>` keeps insertion order. `std::array` and `read_to` throw when the JSON array length does not match.

### Partial override

`jw::override_from_json(data, value)` updates an existing value. Omitted fields and elements stay as they are. A new object key, a new `std::vector` element, `$replace: true`, or a variant whose alternative changes is read with `from_json`, so every required field must be present.

On an object, `{"$replace": true, ...}` replaces the value after the `$replace` key is removed. On an array, `{"$replace": true, "$value": [...]}` replaces it from `$value`. `$replace` must be JSON `true`.

JSON null clears an optional, a map entry, or a `std::vector<std::pair>` entry. On a `std::vector`, null removes the element at that original index. A null past the original end does nothing. On a `std::array` or a `JW_JSON_ARRAY` tuple, null is decoded with `from_json` and the slot stays.

A custom `jw::Converter` implements `static void override_decode(T& data, const Value& value)`.

<details>
<summary>Override examples</summary>

```cpp
struct Address { std::string city; int zip; };
JW_JSON_OBJECT(Address, city, zip)

struct Person {
    std::string name;
    int age;
    std::optional<Address> home;
};
JW_JSON_OBJECT(Person, name, age, home)

struct LabeledAddress : Address { std::string label; };
JW_JSON_OBJECT_DERIVED(LabeledAddress, Address, label)

struct Point { int x; std::optional<int> y; std::optional<Address> place; };
JW_JSON_ARRAY(Point, x, y, place)

struct Circle { double radius; };
struct Rect { double w; double h; };
JW_JSON_OBJECT(Circle, radius)
JW_JSON_OBJECT(Rect, w, h)
using Shape = std::variant<Circle, Rect>;
JW_JSON_VARIANT_TAG(Shape, type, circle, rect)
using ShapeKey = std::variant<Circle, Rect>;
JW_JSON_VARIANT_KEY(ShapeKey, circle, rect)
```

The custom-point rows use the `[x, y]` converter below, not this tuple `Point`.

| Case | Data | Patch | Result |
| --- | --- | --- | --- |
| Object, provided fields only | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}}` | `{"age":31,"home":{"city":"Tokyo"}}` | `{"name":"Ada","age":31,"home":{"city":"Tokyo","zip":1}}` |
| Object, unknown key | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}}` | `{"extra":true,"age":31}` | `{"name":"Ada","age":31,"home":{"city":"Singapore","zip":1}}` |
| Derived object | `{"city":"Singapore","zip":1,"label":"home"}` | `{"zip":9}` | `{"city":"Singapore","zip":9,"label":"home"}` |
| Optional omitted | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}}` | `{"name":"Bea"}` | `{"name":"Bea","age":30,"home":{"city":"Singapore","zip":1}}` |
| Optional removed | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}}` | `{"home":null}` | `{"name":"Ada","age":30}` |
| Optional merged | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":1}}` | `{"home":{"zip":9}}` | `{"name":"Ada","age":30,"home":{"city":"Singapore","zip":9}}` |
| Optional added, incomplete | `{"name":"Ada","age":30}` | `{"home":{"city":"Oslo"}}` | `missing_key` for `zip` |
| Optional added, complete | `{"name":"Ada","age":30}` | `{"home":{"city":"Oslo","zip":3}}` | `{"name":"Ada","age":30,"home":{"city":"Oslo","zip":3}}` |
| Vector, merge and keep the tail | `[{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}]` | `[{"zip":9}]` | `[{"city":"Singapore","zip":9},{"city":"Tokyo","zip":2}]` |
| Vector, append | `[{"city":"Singapore","zip":1}]` | `[{"city":"Singapore"},{"city":"Oslo","zip":3}]` | `[{"city":"Singapore","zip":1},{"city":"Oslo","zip":3}]` |
| Vector, incomplete append | `[{"city":"Singapore","zip":1}]` | `[{"city":"Singapore"},{"city":"Oslo"}]` | `missing_key` for `zip` |
| Vector, null removes the original index | `[10,20,30]` | `[null,5]` | `[5,30]` |
| Vector, nulls clear existing slots | `[10,20]` | `[null,null]` | `[]` |
| Vector, null past the original end | `[10,20]` | `[10,20,null]` | `[10,20]` |
| `std::array<int,3>`, keep the tail | `[1,2,3]` | `[9]` | `[9,2,3]` |
| `std::array<int,2>`, too long | `[1,2]` | `[9,8,7]` | `type_error` |
| `std::array<optional<int>,3>`, null | `[1,2,3]` | `[null,9]` | `[null,9,3]` |
| `std::array<int,2>`, null | `[1,2]` | `[null]` | `type_error` |
| Tuple, keep the tail | `[1,2,{"city":"Singapore","zip":1}]` | `[9]` | `[9,2,{"city":"Singapore","zip":1}]` |
| Tuple, null on an optional slot | `[1,2,{"city":"Singapore","zip":1}]` | `[1,null]` | `[1,null,{"city":"Singapore","zip":1}]` |
| Tuple, null on a required slot | `[1,2,{"city":"Singapore","zip":1}]` | `[null]` | `type_error` |
| Tuple, fill an empty optional, incomplete | `[1,null,null]` | `[1,null,{"city":"Oslo"}]` | `missing_key` for `zip` |
| Tuple, fill an empty optional | `[1,null,null]` | `[1,null,{"city":"Oslo","zip":3}]` | `[1,null,{"city":"Oslo","zip":3}]` |
| Map, update an existing value | `{"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}}` | `{"home":{"zip":9}}` | `{"home":{"city":"Singapore","zip":9},"work":{"city":"Tokyo","zip":2}}` |
| Map, add a key | `{"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}}` | `{"other":{"city":"Oslo","zip":3}}` | `{"home":{"city":"Singapore","zip":1},"other":{"city":"Oslo","zip":3},"work":{"city":"Tokyo","zip":2}}` |
| Map, add a key, incomplete | `{"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}}` | `{"other":{"city":"Oslo"}}` | `missing_key` for `zip` |
| Map, null removes a key | `{"home":{"city":"Singapore","zip":1},"work":{"city":"Tokyo","zip":2}}` | `{"work":null}` | `{"home":{"city":"Singapore","zip":1}}` |
| Pairs, update, remove, and append | `{"b":{"city":"Singapore","zip":1},"a":{"city":"Tokyo","zip":2}}` | `{"b":{"zip":9},"a":null,"c":{"city":"Oslo","zip":3}}` | `{"b":{"city":"Singapore","zip":9},"c":{"city":"Oslo","zip":3}}` |
| Scalar | `30` | `31` | `31` |
| Enum | `"Ok"` | `"Error"` | `"Error"` |
| `Value` | `{"a":1}` | `{"b":2}` | `{"b":2}` |
| Tag variant, same alternative | `{"type":"circle","radius":1.5}` | `{"radius":2}` | `{"type":"circle","radius":2}` |
| Tag variant, type change, incomplete | `{"type":"circle","radius":1.5}` | `{"type":"rect","w":2}` | `missing_key` for `h` |
| Tag variant, type change | `{"type":"circle","radius":1.5}` | `{"type":"rect","w":2,"h":3}` | `{"type":"rect","w":2,"h":3}` |
| Key variant, same alternative | `{"circle":{"radius":1.5}}` | `{"circle":{"radius":2}}` | `{"circle":{"radius":2}}` |
| Key variant, type change, incomplete | `{"circle":{"radius":1.5}}` | `{"rect":{"w":2}}` | `missing_key` for `h` |
| Key variant, type change | `{"circle":{"radius":1.5}}` | `{"rect":{"w":2,"h":3}}` | `{"rect":{"w":2,"h":3}}` |
| Key variant, two keys | `{"circle":{"radius":1.5}}` | `{"circle":{"radius":2},"rect":{"w":1,"h":1}}` | `type_error` |
| Object `$replace` | `{"city":"Singapore","zip":1}` | `{"$replace":true,"city":"Tokyo","zip":9}` | `{"city":"Tokyo","zip":9}` |
| Object `$replace`, missing a required field | `{"city":"Singapore","zip":1}` | `{"$replace":true,"city":"Tokyo"}` | `missing_key` for `zip` |
| Array `$replace` | `[{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}]` | `{"$replace":true,"$value":[{"city":"Oslo","zip":3}]}` | `[{"city":"Oslo","zip":3}]` |
| Array `$replace`, missing `$value` | `[{"city":"Singapore","zip":1},{"city":"Tokyo","zip":2}]` | `{"$replace":true}` | `missing_key` for `$value` |
| `$replace` not true | `{"city":"Singapore","zip":1}` | `{"$replace":false,"city":"Tokyo","zip":1}` | `type_error` |
| Custom point `[x,y]`, partial | `[1,2]` | `[9]` | `[9,2]` |
| Custom point `[x,y]`, `$replace` | `[1,2]` | `{"$replace":true,"$value":[3,4]}` | `[3,4]` |

</details>

### Custom types

`JW_JSON_OBJECT` is invoked at global scope and accepts up to 32 fields. A `std::optional` field is omitted when empty.

```cpp
struct Address {
    std::string city;
    int zip;
};

JW_JSON_OBJECT(Address, city, zip)
```

`JW_JSON_OBJECT_DERIVED` is invoked at global scope. It takes the derived type, one public base registered with `JW_JSON_OBJECT` or `JW_JSON_OBJECT_DERIVED`, and up to 32 fields of its own. Zero own fields is allowed. Inherited fields do not count toward that cap. Field order is the base fields, then the derived fields. A chain flattens the same way. The base keeps its own registration.

```cpp
struct LabeledAddress : Address {
    std::string label;
};

JW_JSON_OBJECT_DERIVED(LabeledAddress, Address, label)
```

`{"city": "Singapore", "zip": 123456, "label": "home"}` is a `LabeledAddress`. `{"city": "Singapore", "zip": 123456}` is still an `Address`. A missing `city` or `zip` throws `jw::missing_key`.

`JW_JSON_ARRAY` is invoked at global scope and accepts up to 32 fields. The value is a JSON array in field order, like a TypeScript tuple `[x: number, y?: number, z?: number]`. Each position's schema `description` is the field name. The minimum length is one past the last field that is not `std::optional`. Trailing empty optionals are omitted. An empty optional before a later present field is JSON null. A shorter array, a longer array, or a value that is not an array throws `jw::type_error`.

```cpp
struct Point {
    int x;
    std::optional<int> y;
    std::optional<int> z;
};

JW_JSON_ARRAY(Point, x, y, z)
```

`{1, std::nullopt, std::nullopt}` is `[1]`. `{1, 2, std::nullopt}` is `[1, 2]`. `{1, 2, 3}` is `[1, 2, 3]`. `{1, std::nullopt, 3}` is `[1, null, 3]`.

`JW_JSON_ARRAY_DERIVED` appends positions the same way. The base is registered with `JW_JSON_ARRAY` or `JW_JSON_ARRAY_DERIVED`. The minimum length still runs through the last field that is not `std::optional`, across the whole list.

```cpp
struct WeightedPoint : Point {
    std::optional<int> w;
};

JW_JSON_ARRAY_DERIVED(WeightedPoint, Point, w)
```

`{1, std::nullopt, std::nullopt, std::nullopt}` is `[1]`. `{1, std::nullopt, std::nullopt, 4}` is `[1, null, null, 4]`. A required field after those optionals extends the minimum through that field.

`JW_JSON_ENUM` is invoked at global scope and accepts up to 32 enumerators. Each value is read and written as a JSON string of the enumerator name. A JSON number, an unknown name, or an unlisted enumerator throws `jw::type_error`.

```cpp
enum class Status { Ok, Error };

JW_JSON_ENUM(Status, Ok, Error)
```

Specialize `jw::EnumTraits<T>` for custom names or more than 32 enumerators. `entries()` returns pairs of enumerator and name. The first match is used when two enumerators share a value.

`JW_JSON_VARIANT_TAG` and `JW_JSON_VARIANT_KEY` are invoked at global scope and accept up to 32 names. The registered type is a using-alias, or a class that publicly inherits `std::variant` and its constructors (`using variant::variant`). `std::variant<Circle, Rect>` contains a comma, so it cannot be a macro argument. Names follow the alternative order and are written as JSON strings. The registration belongs to that type, so a variant is registered with only one of the two macros. Two aliases of the same `std::variant` are the same type. A derived class is a different type and needs its own registration.

`JW_JSON_VARIANT_TAG` selects the alternative from the value of a field. That same object is the payload, so each alternative must encode as a JSON object. Encode writes the alternative's fields, then the tag. A missing tag throws `jw::missing_key`. An unknown name, a tag that is not a string, a value that is not an object, or an alternative that does not encode as an object throws `jw::type_error`. The tag key should not also be a field of the alternative, because encode replaces that key with the tag.

```cpp
struct Circle {
    double radius;
};

struct Rect {
    double w;
    double h;
};

JW_JSON_OBJECT(Circle, radius)
JW_JSON_OBJECT(Rect, w, h)

using Shape = std::variant<Circle, Rect>;

JW_JSON_VARIANT_TAG(Shape, type, circle, rect)
```

`{"type": "circle", "radius": 0.5}` and `{"type": "rect", "w": 2, "h": 3}` both decode. The tag field may appear anywhere in the object.

`JW_JSON_VARIANT_KEY` selects the alternative from which key is present. The object must contain exactly one key, and that key's value is the payload. The payload can be any convertible JSON value. Zero keys, extra keys, or an unknown key throws `jw::type_error`.

```cpp
using Setting = std::variant<int, std::string>;

JW_JSON_VARIANT_KEY(Setting, number, text)
```

This reads and writes `{"number": 1}` and `{"text": "hi"}`. The same macro with `circle` and `rect` reads and writes `{"circle": {"radius": 0.5}}`.

A class that inherits the variant uses the same macro:

```cpp
struct Place : std::variant<Address, Point> {
    using variant::variant;
};

JW_JSON_VARIANT_KEY(Place, address, point)
```

`Place{Address{"Singapore", 123456}}` writes `{"address": {"city": "Singapore", "zip": 123456}}`. `Place{Point{1, 2, std::nullopt}}` writes `{"point": [1, 2]}`.

Specialize `jw::VariantTraits<T>` for more than 32 alternatives, or for a name that is not an identifier. `names()` returns the JSON names in alternative order. Tag mode also defines `tag()` as the discriminator field name. Key mode omits `tag()`.

For a type these macros do not cover, specialize `jw::Converter<T>` with `encode`, `decode`, `override_decode`, and `schema`.

### Custom converter

This is how to create a custom converter. `Point` is stored as `[x, y]` through `jw::Converter<Point>`.

Content of [example_converter.cpp](example_converter.cpp)

```cpp
#include "jwrap/jwrap.hpp"
#include "jwrap/yyjson/yyjson.c"
#include <iostream>
#include <string>

struct Point
{
	int x;
	int y;
};

namespace jw
{
	template <> struct Converter<Point>
	{
		static Value encode(const Point& point)
		{
			Value result = array();
			result.push(point.x).push(point.y);
			return result;
		}

		static Point decode(const Value& value)
		{
			if (!value.is_array() || value.size() != 2) throw type_error("Expected JSON array [x, y]");

			return Point{value.at<int>(0), value.at<int>(1)};
		}

		static void override_decode(Point& point, const Value& value)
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

struct Marker
{
	std::string name;
	Point position;
};

JW_JSON_OBJECT(Marker, name, position)

int main()
{
	Marker original{"origin", {1, 2}};

	// C++ struct -> JSON
	auto value = jw::to_value(original);
	std::string text = jw::stringify(value, true);

	std::cout << text << "\n\n";

	// JSON -> C++ struct
	auto parsed = jw::parse(text);
	Marker copy = jw::from_json<Marker>(parsed);

	std::cout << copy.name << '\n';
	std::cout << copy.position.x << '\n';
	std::cout << copy.position.y << '\n';

	std::cout << '\n' << jw::stringify(jw::schema::of<Marker>(), true) << '\n';
}
```

**Output:**

```
{
    "name": "origin",
    "position": [
        1,
        2
    ]
}

origin
1
2

{
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "title": "Marker",
    "type": "object",
    "properties": {
        "name": {
            "type": "string"
        },
        "position": {
            "type": "array",
            "items": {
                "type": "integer"
            },
            "minItems": 2,
            "maxItems": 2
        }
    },
    "required": [
        "name",
        "position"
    ]
}
```

### JSON Schema

`jw::schema::of<T>()` returns a JSON Schema draft 2020-12 document. Types registered with `JW_JSON_OBJECT`, `JW_JSON_OBJECT_DERIVED`, `JW_JSON_ARRAY`, `JW_JSON_ARRAY_DERIVED`, `JW_JSON_ENUM`, `JW_JSON_VARIANT_TAG`, or `JW_JSON_VARIANT_KEY` need no extra registration. Only the outermost `of<T>()` sets `$schema`.

```cpp
jw::Value schema = jw::schema::of<User>();
std::string text = jw::stringify(schema, true);
```

**Output:**

```json
{
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "title": "User",
    "type": "object",
    "properties": {
        "name": {
            "type": "string"
        },
        "age": {
            "type": "integer"
        },
        "role": {
            "title": "Role",
            "type": "string",
            "enum": [
                "Admin",
                "Member"
            ]
        },
        "tags": {
            "type": "array",
            "items": {
                "type": "string"
            }
        },
        "address": {
            "title": "Address",
            "type": "object",
            "properties": {
                "city": {
                    "type": "string"
                },
                "zip": {
                    "type": "integer"
                }
            },
            "required": [
                "city",
                "zip"
            ]
        },
        "position": {
            "title": "Point",
            "type": "array",
            "prefixItems": [
                {
                    "description": "x",
                    "type": "integer"
                },
                {
                    "description": "y",
                    "anyOf": [
                        {
                            "type": "integer"
                        },
                        {
                            "type": "null"
                        }
                    ]
                },
                {
                    "description": "z",
                    "anyOf": [
                        {
                            "type": "integer"
                        },
                        {
                            "type": "null"
                        }
                    ]
                }
            ],
            "items": false,
            "minItems": 1,
            "maxItems": 3
        }
    },
    "required": [
        "name",
        "age",
        "role",
        "tags",
        "address",
        "position"
    ]
}
```

A struct is an object. Fields stay in registration order. A `std::optional` field is left out of `required`. Every other field is required. The optional schema accepts the inner type or null, because a missing key and JSON null both read as `nullopt`. Extra object keys stay allowed. A type registered with `JW_JSON_ARRAY` is a tuple. `prefixItems` follows field order, and each entry's `description` is the field name. `items` is false. `minItems` counts through the last field that is not `std::optional`, and `maxItems` is the field count. An optional position accepts the inner type or null, because a present null and a missing tail slot both read as `nullopt`. A type registered with `JW_JSON_OBJECT_DERIVED` is one object whose fields are the base fields followed by its own. A type registered with `JW_JSON_ARRAY_DERIVED` is one tuple whose positions are the base positions followed by its own. A `std::vector` is an array of its element schema. `std::array` and a C array set `minItems` and `maxItems`. A `std::map` or `std::vector<std::pair>` is an object whose `additionalProperties` is the value schema. An enum is a string limited to the registered names, in registration order.

A tag variant is `oneOf`. Each branch is that alternative's object schema plus a `const` tag, and the tag is required. A key variant is `oneOf` single-key objects, and each branch forbids other keys. A tagged alternative has to encode as an object, or building the schema throws `jw::type_error`. A class that inherits `std::variant` is still a `oneOf` under its own `title`.

A type that contains itself, such as a node with `std::vector<Node> children`, keeps that nested occurrence as a `$ref` into `$defs`. The macros store the type name for `title` and for that `$defs` key. A hand-written traits specialization without `type_name()` produces a schema with no title. A recursive type still needs the name.

The same namespace builds fragments for a custom `schema()` method. `string`, `boolean`, `integer`, `number`, and `null` are the JSON types. `any` accepts any value. `array` takes the item schema and, optionally, a minimum and a maximum length. `map` is an object with `additionalProperties`. `enumeration` is a string enum. `any_of`, `one_of`, and `all_of` wrap a list of schemas. `nullable` adds null beside a schema.

`required` and `optional` mark a field of `object`. `optional` leaves the name out of `required`. It does not allow null; wrap the field schema in `nullable` for that.

```cpp
jw::schema::object({
    jw::schema::required("name", jw::schema::string()),
    jw::schema::optional("nickname", jw::schema::nullable(jw::schema::string())),
});
```

`ref` points at a `$defs` entry. `defs` attaches those entries to a schema. The name passed to `ref` is the key, so `ref("Node")` is `#/$defs/Node`. An optional origin prefixes that pointer with another document, so `ref("Node", "tree.json")` is `tree.json#/$defs/Node`. The origin is the document URI without a fragment, and a name's `/` and `~` are still escaped only inside the pointer.

```cpp
jw::Value node = jw::schema::object({
    jw::schema::required("label", jw::schema::string()),
    jw::schema::required("children", jw::schema::array(jw::schema::ref("Node"))),
});

jw::Value tree = jw::schema::defs(node, {{"Node", node}});
```

`Point` in the custom converter above is `jw::schema::array(jw::schema::integer(), 2, 2)`. Inside `schema()`, call `jw::schema::of<T>()` for another registered type.

### Errors and yyjson handles

`jw::parse_error`, `jw::type_error`, and `jw::missing_key` derive from `jw::error`. Number conversions throw `std::out_of_range` when the value does not fit. NaN and infinity cannot be encoded.

`mut_val()` and `mut_doc()` return the `yyjson_mut_val*` and `yyjson_mut_doc*` owned by the value. Do not free them.

## License

MIT License. See [LICENSE file](LICENSE).  
Please refer me with:

    Copyright (c) Nicolas VENTER. All rights reserved.
