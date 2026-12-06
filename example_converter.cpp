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
