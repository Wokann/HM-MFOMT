#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include "nlohmann/json.hpp"

using Json = nlohmann::json;
using std::string;

static int Integer(Json const & value, int minimum, int maximum)
{
    if (!value.is_number_integer() || value < minimum || value > maximum)
        throw std::runtime_error("integer out of range: " + value.dump());
    return value.get<int>();
}

static string Symbol(Json const & value, string const & prefix)
{
    string name = value.get<string>();
    if (name.compare(0, prefix.size(), prefix) || name.size() == prefix.size()
        || name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != string::npos)
        throw std::runtime_error("invalid " + prefix + "symbol: " + name);
    return name;
}

static string Tilemap(string const & directory, Json const & state, int cells)
{
    string name = state.at("tilemap").get<string>();
    if (name.size() <= 4 || name.substr(name.size() - 4) != ".map"
        || name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-") != string::npos)
        throw std::runtime_error("expected a local .map filename: " + name);

    string path = directory + name;
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input || input.tellg() != 2 * cells)
        throw std::runtime_error(path + ": expected " + std::to_string(cells) + " 16-bit tile entries");
    return path;
}

static Json ReadJson(string const & path)
{
    std::ifstream input(path);
    if (!input)
        throw std::runtime_error("cannot open " + path);
    try {
        std::vector<std::set<string>> keys;
        return Json::parse(input, [&](int, Json::parse_event_t event, Json & value) {
            if (event == Json::parse_event_t::object_start)
                keys.emplace_back();
            else if (event == Json::parse_event_t::object_end)
                keys.pop_back();
            else if (event == Json::parse_event_t::key && !keys.back().insert(value.get<string>()).second)
                throw std::runtime_error(path + ": duplicate key " + value.dump());
            return true;
        });
    } catch (Json::exception const & error) {
        throw std::runtime_error(path + ": " + error.what());
    }
}

using Layouts = std::map<string, Json>;

static Layouts ReadLayouts()
{
    auto registry = ReadJson("data/maps/registry.json").at("layouts");
    if (!registry.is_object() || registry.empty())
        throw std::runtime_error("expected a nonempty layouts object");
    Layouts layouts;
    for (auto const & entry : registry.items()) {
        string path = entry.value().get<string>();
        static const std::regex layoutPath("[a-zA-Z0-9_-]+/layouts/[a-zA-Z0-9_-]+/layout[.]json");
        if (!std::regex_match(path, layoutPath))
            throw std::runtime_error("invalid layout path: " + path);
        Json layout = ReadJson("data/maps/" + path);
        unsigned width = Integer(layout.at("width"), 1, 0xffff);
        unsigned height = Integer(layout.at("height"), 1, 0xffff);
        // WorldMap allocates this many cells per background and terrain grid.
        if (width * height > 0x3c80u)
            throw std::runtime_error(path + ": layout exceeds world map capacity");
        layouts.emplace(entry.key(), std::move(layout));
    }
    return layouts;
}

static string Script(Json const & value)
{
    return value.is_null() ? "0" : Symbol(value, "EventScript_");
}

static void WriteTerrain(Json const & terrain, int width, int height, string const & region)
{
    auto const & attributes = terrain.at("attributes");
    if (!attributes.is_object() || attributes.empty() || attributes.size() > 256)
        throw std::runtime_error("expected 1 to 256 terrain attributes");
    std::cout << "FieldRenderTileAttributes const " << Symbol(terrain.at("attributesSymbol"), "g") << "[] = {\n";
    for (size_t i = 0; i < attributes.size(); ++i) {
        string key = std::to_string(i);
        if (!attributes.contains(key))
            throw std::runtime_error("missing terrain attribute " + key);
        auto const & field = attributes.at(key);
        std::cout << std::boolalpha << "    { { " << field.at("blocksMovement").get<bool>()
                  << ", " << field.at("water").get<bool>() << ", " << Script(field.at("step"))
                  << ", " << Script(field.at("interact")) << " } },\n";
    }
    std::cout << "};\n\n";

    auto const & grids = terrain.at("grid");
    auto const & selected = grids.is_object() ? grids.at(region) : grids;
    auto const & grid = selected.is_string() ? grids.at(selected.get<string>()) : selected;
    if (!grid.is_array() || grid.size() != static_cast<size_t>(height))
        throw std::runtime_error("terrain row count does not match layout height");
    std::cout << "u8 const " << Symbol(terrain.at("gridSymbol"), "g") << "[][" << width << "] ALIGN(4) = {\n";
    for (int y = 0; y < height; ++y) {
        auto const & row = grid.at(y);
        if (!row.is_array() || row.size() != static_cast<size_t>(width))
            throw std::runtime_error("terrain width mismatch at row " + std::to_string(y));
        std::cout << "    { ";
        for (int x = 0; x < width; ++x) {
            auto const & id = row.at(x);
            if (!id.is_number_integer() || id < 0 || id >= attributes.size())
                throw std::runtime_error("invalid attribute at " + std::to_string(x) + ", " + std::to_string(y));
            std::cout << id << (x + 1 == width ? " },\n" : ", ");
        }
    }
    std::cout << "};\n";
}

static void CompileTerrain(Layouts const & layouts, string const & source, string const & region)
{
    Json terrain = ReadJson(source);
    int width = 0;
    int height = 0;
    for (auto const & entry : layouts) {
        auto const & layout = entry.second;
        if (layout.at("terrain").is_null() || "data/maps/" + layout.at("terrain").get<string>() != source)
            continue;
        if (width && (layout.at("width") != width || layout.at("height") != height))
            throw std::runtime_error("shared terrain has incompatible dimensions in " + entry.first);
        width = layout.at("width");
        height = layout.at("height");
    }
    if (!width)
        throw std::runtime_error("terrain has no registered layout");

    WriteTerrain(terrain, width, height, region);
}

static string Resource(Json const & value)
{
    return value.is_null() ? "nullptr" : Symbol(value, "g");
}

static void WriteLayout(Json const & layout)
{
    auto const & palettes = layout.at("palettes");
    auto const & layers = layout.at("layers");
    if (!palettes.is_array() || palettes.size() != 2 || !layers.is_array() || layers.size() != 3)
        throw std::runtime_error("expected two palette slots and three layers");
    string attributes = "nullptr";
    string grid = "nullptr";
    if (!layout.at("terrain").is_null()) {
        string path = layout.at("terrain").get<string>();
        static const std::regex terrainPath("[a-zA-Z0-9_-]+/(layouts/[a-zA-Z0-9_-]+/)?terrain[.]json");
        if (!std::regex_match(path, terrainPath))
            throw std::runtime_error("invalid terrain path: " + path);
        Json terrain = ReadJson("data/maps/" + path);
        attributes = Symbol(terrain.at("attributesSymbol"), "g");
        grid = Symbol(terrain.at("gridSymbol"), "g");
    }
    std::cout << "    {\n"
              << "        " << Symbol(layout.at("tiles"), "g") << ",\n"
              << "        { " << Resource(palettes[0]) << ", " << Resource(palettes[1]) << " },\n"
              << "        { " << Resource(layers[0]) << ", " << Resource(layers[1]) << ", " << Resource(layers[2]) << " },\n"
              << "        " << attributes << ",\n"
              << "        " << grid << ",\n"
              << "        " << layout.at("width") << ", " << layout.at("height") << ", "
              << Symbol(layout.at("environment"), "MAP_ENVIRONMENT_") << ", { 0, 0, 0 },\n"
              << "    },\n";
}

static void CompileLayouts(Layouts const & layouts)
{
    std::ifstream input("include/map_selection.h");
    std::regex id(R"(^\s*(MAP_DATA_\w+)\s*=\s*(\d+)\s*,)");
    std::map<unsigned long, string> order;
    std::set<string> names;
    string line;
    std::smatch match;
    while (std::getline(input, line)) {
        if (!std::regex_search(line, match, id))
            continue;
        string name = match[1];
        if (!names.insert(name).second || !order.emplace(std::stoul(match[2]), name).second)
            throw std::runtime_error("duplicate layout ID: " + name);
    }
    for (auto const & entry : layouts)
        if (!names.count(entry.first))
            throw std::runtime_error("missing layout ID in include/map_selection.h: " + entry.first);
    unsigned long next = 0;
    for (auto const & entry : order) {
        if (entry.first != next++)
            throw std::runtime_error("gap in layout IDs before " + entry.second);
        if (!layouts.count(entry.second))
            throw std::runtime_error("unregistered layout: " + entry.second);
        WriteLayout(layouts.at(entry.second));
    }
}

static void CompileLocations(Layouts const & layouts)
{
    Json locations = ReadJson("data/maps/registry.json").at("locations");
    if (!locations.is_array() || locations.empty())
        throw std::runtime_error("expected a nonempty locations array");

    std::set<string> maps;
    string pending;
    for (string path : locations) {
        if (!std::regex_match(path, std::regex("[a-zA-Z0-9_-]+/map[.]json")))
            throw std::runtime_error("invalid location path: " + path);
        Json location = ReadJson("data/maps/" + path);
        string map = Symbol(location.at("map"), "MAP_");
        if (!maps.insert(map).second)
            throw std::runtime_error("duplicate location: " + map);

        auto resolve = [&](Json const & value) {
            string name = Symbol(value, "MAP_DATA_");
            if (!layouts.count(name))
                throw std::runtime_error(map + ": unknown layout " + name);
            return name;
        };
        string normal = resolve(location.at("layout"));
        bool seasonal = location.contains("winter");
        bool upgraded = location.contains("upgrade");
        if ((seasonal && upgraded) || upgraded != location.contains("levels"))
            throw std::runtime_error(path + ": inconsistent layout variants");

        // Adjacent locations can share one return, as on the summit.
        if (!pending.empty() && (seasonal || upgraded || pending != normal))
            std::cout << "        return " << pending << ";\n";
        pending.clear();
        std::cout << "    case " << map << ":\n";
        if (seasonal) {
            string winter = resolve(location.at("winter"));
            std::cout << "        return season != SEASON_WINTER ? " << normal << " : " << winter << ";\n";
        } else if (upgraded) {
            string selector = location.at("upgrade").get<string>();
            if (selector != "house" && selector != "barn" && selector != "coop")
                throw std::runtime_error(path + ": unknown upgrade type " + selector);
            auto const & levels = location.at("levels");
            if (!levels.is_object() || levels.empty())
                throw std::runtime_error(path + ": expected numbered upgrades");
            std::cout << "        switch (" << selector << ") {\n"
                      << "        case 0: return " << normal << ";\n";
            for (size_t i = 1; i <= levels.size(); ++i)
                std::cout << "        case " << i << ": return " << resolve(levels.at(std::to_string(i))) << ";\n";
            std::cout << "        }\n        break;\n";
        } else {
            pending = normal;
        }
    }
    if (!pending.empty())
        std::cout << "        return " << pending << ";\n";
}

static void CheckLayout(Layouts const & layouts, string const & name, int right, int bottom)
{
    if (!layouts.count(name))
        throw std::runtime_error("unknown layout: " + name);
    auto const & layout = layouts.at(name);
    if (right > layout.at("width") || bottom > layout.at("height"))
        throw std::runtime_error("rectangle exceeds " + name);
}

static void WriteTilemaps(string const & directory, string const & id, Json const & door, int cells)
{
    string closed = Tilemap(directory, door.at("closed"), cells);
    string open = Tilemap(directory, door.at("open"), cells);
    std::cout << "#define " << id << "_CLOSED_MAP \"" << closed << "\"\n"
              << "#define " << id << "_OPEN_MAP \"" << open << "\"\n";
}

static void CompileDoor(string const & path, Layouts const & layouts, std::set<string> & ids)
{
    Json door = ReadJson(path);
    string id = Symbol(door.at("door"), "DOOR_");
    if (!ids.insert(id).second)
        throw std::runtime_error("duplicate door: " + id);
    string layout = Symbol(door.at("layout"), "MAP_DATA_");
    string directory = path.substr(0, path.rfind('/') + 1);
    auto const & origin = door.at("originTiles");
    auto const & size = door.at("sizeTiles");
    if (!origin.is_array() || origin.size() != 2 || !size.is_array() || size.size() != 2)
        throw std::runtime_error("originTiles and sizeTiles must be pairs");
    int x = Integer(origin.at(0), 0, 255);
    int y = Integer(origin.at(1), 0, 255);
    int width = Integer(size.at(0), 1, 255);
    int height = Integer(size.at(1), 1, 255);
    CheckLayout(layouts, layout, x + width, y + height);
    int layer = Integer(door.at("layer"), 0, 2);
    auto const & closed = door.at("closed");
    auto const & open = door.at("open");
    bool blocked = closed.at("terrain") == "blocked";
    bool clear = open.at("terrain") == "clear";
    if ((!blocked && closed.at("terrain") != "preserve") || (!clear && open.at("terrain") != "preserve"))
        throw std::runtime_error("unknown door terrain operation");
    if (blocked != closed.contains("interact") || open.contains("interact"))
        throw std::runtime_error("only blocked doors require an interaction script");

    // A null terrain pointer preserves the underlying terrain. Clearing it
    // instead draws from the shared fifteen-cell zero grid.
    int cells = width * height;
    if (clear && cells > 15)
        throw std::runtime_error("door exceeds the shared 15-cell clear patch");
    if (blocked)
        std::cout << "#define " << id << "_INTERACT " << Symbol(closed.at("interact"), "EventScript_") << '\n';
    std::cout << "#define " << id << "_ORIGIN " << x << ", " << y << '\n'
              << "#define " << id << "_SIZE " << width << ", " << height << '\n'
              << "#define " << id << "_CELLS " << cells << '\n'
              << "#define " << id << "_OPEN_TERRAIN "
              << (clear ? "gFieldRenderClearTileAttributes, gFieldRenderClearPatchIndices[0]" : "nullptr, nullptr") << '\n'
              << "#define " << id << "_LAYERS(map) { ";
    for (int i = 0; i < 3; ++i)
        std::cout << (i == layer ? "map" : "nullptr") << (i == 2 ? " }\n" : ", ");
    WriteTilemaps(directory, id, door, cells);
    if (door.contains("winter")) {
        auto const & winter = door.at("winter");
        CheckLayout(layouts, Symbol(winter.at("layout"), "MAP_DATA_"), x + width, y + height);
        for (auto state : {"closed", "open"}) {
            if (winter.at(state).at("terrain") != "preserve" || winter.at(state).contains("interact"))
                throw std::runtime_error("winter overlays only replace graphics");
        }
        WriteTilemaps(directory, id + "_WINTER", winter, cells);
    }
}

static void CompileScene(Json const & scene)
{
    for (auto const & patch : scene.at("patches")) {
        string name = Symbol(patch.at("symbol"), "g");
        auto const & size = patch.at("sizeTiles");
        auto const & layers = patch.at("layers");
        auto const & grid = patch.at("terrainGrid");
        auto const & attributes = patch.at("terrainAttributes");
        if (!size.is_array() || size.size() != 2 || !layers.is_array() || layers.size() != 3
            || grid.is_null() != attributes.is_null())
            throw std::runtime_error(name + ": expected dimensions, three layers and paired terrain references");

        bool festival = patch.contains("tiles");
        std::cout << (festival ? "FestivalMapVisual" : "FieldRenderRectDescriptor")
                  << " const " << name << " = {\n    " << (festival ? "{ " : "")
                  << Integer(size[0], 1, 255) << ", " << Integer(size[1], 1, 255) << ",\n"
                  << "    { " << Resource(layers[0]) << ", " << Resource(layers[1])
                  << ", " << Resource(layers[2]) << " },\n"
                  << "    " << Resource(attributes) << ", " << Resource(grid)
                  << (grid.is_null() ? "" : "[0]");
        if (festival) {
            auto const & palettes = patch.at("palettes");
            if (!palettes.is_array() || palettes.size() != 2)
                throw std::runtime_error(name + ": expected two palette slots");
            int first = Integer(patch.at("firstPaletteBank"), 1, 15);
            std::cout << " },\n    " << Symbol(patch.at("tiles"), "g") << ", "
                      << Integer(patch.at("destinationTile"), 0, 1023) << ",\n"
                      << "    { " << Symbol(palettes[0], "g") << ", " << Resource(palettes[1])
                      << " }, " << first << ", " << Integer(patch.at("paletteBankCount"), 1, 16 - first);
        }
        std::cout << ",\n};\n\n";
    }
}

static void CompilePlacements(Layouts const & layouts, std::vector<Json> const & scenes,
                              std::map<string, Json> const & terrains)
{
    std::map<string, Json> sizes;
    std::set<string> ids;
    for (auto const & scene : scenes) {
        for (auto const & patch : scene.at("patches")) {
            string name = Symbol(patch.at("symbol"), "g");
            if (!patch.at("terrainGrid").is_null()) {
                string grid = Symbol(patch.at("terrainGrid"), "g");
                if (!terrains.count(grid) || terrains.at(grid).at("attributesSymbol") != patch.at("terrainAttributes"))
                    throw std::runtime_error(name + ": missing or mismatched terrain " + grid);
                auto const & rows = terrains.at(grid).at("grid");
                auto const & size = patch.at("sizeTiles");
                // Winter buildings use fewer rows of the same terrain grid.
                if (rows.empty() || size.at(0) != rows.at(0).size() || size.at(1) > rows.size())
                    throw std::runtime_error(name + ": incompatible terrain dimensions for " + grid);
            }
            if (!sizes.emplace(name, patch.at("sizeTiles")).second)
                throw std::runtime_error("duplicate scene patch " + name);
        }
    }

    for (auto const & scene : scenes) {
        for (auto const & placement : scene.at("placements")) {
            string id = Symbol(placement.at("id"), "");
            if (!ids.insert(id).second)
                throw std::runtime_error("duplicate placement " + id);
            string layout = Symbol(placement.at("layout"), "MAP_DATA_");
            auto const & origin = placement.at("originTiles");
            auto const & patches = placement.at("patches");
            if (!origin.is_array() || origin.size() != 2 || !patches.is_array() || patches.empty())
                throw std::runtime_error(id + ": expected an origin and at least one patch");
            int x = Integer(origin[0], 0, 65535);
            int y = Integer(origin[1], 0, 65535);
            for (auto const & patch : patches) {
                string name = Symbol(patch, "g");
                if (!sizes.count(name))
                    throw std::runtime_error(id + ": unknown patch " + name);
                auto const & size = sizes.at(name);
                CheckLayout(layouts, layout, x + Integer(size.at(0), 1, 255),
                            y + Integer(size.at(1), 1, 255));
            }
            string macro = "PLACEMENT_" + id;
            std::cout << "#define " << macro << "_X " << x << "\n"
                      << "#define " << macro << "_Y " << y << "\n"
                      << "#define " << macro << " " << macro << "_X, " << macro << "_Y\n";
        }
    }
}

static void CompileFishing(Layouts const & layouts, int count, char ** files)
{
    // The game uses the first matching rectangle. Keep this order across maps.
    std::map<int, std::pair<string, Json>> regions;
    auto locations = ReadJson("data/maps/registry.json").at("locations");
    std::set<string> registered(locations.begin(), locations.end());
    for (int i = 0; i < count; ++i) {
        string path = files[i];
        string location = path.substr(0, path.rfind('/') + 1) + "map.json";
        if (!registered.count(location.substr(string("data/maps/").size())))
            throw std::runtime_error(path + ": unregistered location");
        auto map = ReadJson(location);
        auto areas = ReadJson(path);
        if (!areas.is_object())
            throw std::runtime_error(path + ": expected numbered fishing areas");
        for (auto const & entry : areas.items()) {
            int index = std::stoi(entry.key());
            if (index < 0 || std::to_string(index) != entry.key()
                || !regions.emplace(index, std::make_pair(Symbol(map.at("map"), "MAP_"), entry.value())).second)
                throw std::runtime_error(path + ": invalid or duplicate fishing area index " + entry.key());

            auto const & bounds = entry.value().at("boundsTiles");
            if (!bounds.is_array() || bounds.size() != 4)
                throw std::runtime_error(path + ": expected four fishing area coordinates");
            int right = Integer(bounds[2], Integer(bounds[0], 0, 65535), 65535);
            int bottom = Integer(bounds[3], Integer(bounds[1], 0, 65535), 65535);
            CheckLayout(layouts, map.at("layout"), right + 1, bottom + 1);
            if (map.contains("winter"))
                CheckLayout(layouts, map.at("winter"), right + 1, bottom + 1);
        }
    }
    if (regions.empty())
        throw std::runtime_error("no fishing areas");
    for (auto const & [index, record] : regions) {
        auto const & area = record.second;
        std::cout << "    { " << record.first;
        for (auto const & coord : area.at("boundsTiles"))
            std::cout << ", " << coord;
        std::cout << ", " << Symbol(area.at("area"), "FISHING_AREA_") << " },\n";
    }
}

static void CompileFieldItems(Layouts const & layouts, int count, char ** files)
{
    std::ifstream header("include/field_item_records.h");
    if (!header)
        throw std::runtime_error("cannot open include/field_item_records.h");

    std::regex slot(R"(^\s*#define\s+(FIELD_ITEM_([A-Z]+)_SLOT_[0-9]+)\s)");
    std::regex kind(R"(^\s*(FIELD_ITEM_[A-Z0-9_]+)\s*=)");
    std::map<string, string> seasons;
    std::set<string> kinds;
    std::set<string> groups;
    std::smatch match;
    string line;
    while (std::getline(header, line)) {
        if (std::regex_search(line, match, slot)) {
            string season = match[2];
            for (char & ch : season)
                ch += 'a' - 'A';
            groups.insert(season);
            seasons.emplace(match[1], season);
        } else if (std::regex_search(line, match, kind)) {
            kinds.insert(match[1]);
        }
    }

    auto locations = ReadJson("data/maps/registry.json").at("locations");
    std::set<string> registered(locations.begin(), locations.end());
    for (int i = 0; i < count; ++i) {
        string path = files[i];
        string location = path.substr(0, path.rfind('/') + 1) + "map.json";
        if (!registered.count(location.substr(string("data/maps/").size())))
            throw std::runtime_error(path + ": unregistered location");

        Json map = ReadJson(location);
        string id = Symbol(map.at("map"), "MAP_");
        Json records = ReadJson(path);
        if (!records.is_object())
            throw std::runtime_error(path + ": expected seasonal field item groups");
        for (auto const & group : records.items()) {
            string const & season = group.key();
            if (!groups.count(season) || !group.value().is_object())
                throw std::runtime_error(path + ": invalid group " + season);
            string layout = Symbol(map.at("layout"), "MAP_DATA_");
            if (season == "winter" && map.contains("winter"))
                layout = Symbol(map.at("winter"), "MAP_DATA_");
            for (auto const & entry : group.value().items()) {
                string const & key = entry.key();
                auto it = seasons.find(key);
                if (it == seasons.end() || it->second != season)
                    throw std::runtime_error(path + ": unknown, repeated or misplaced slot " + key);
                seasons.erase(it);
                if (entry.value().is_null()) {
                    std::cout << "    [" << key << "] = { 0, MAP_NONE, 0, 0 },\n";
                    continue;
                }

                string item = Symbol(entry.value().at("item"), "FIELD_ITEM_");
                auto const & pos = entry.value().at("positionPixels");
                if (!kinds.count(item) || !pos.is_array() || pos.size() != 2)
                    throw std::runtime_error(path + ": invalid item or position for " + key);
                int x = Integer(pos[0], 0, 32767);
                int y = Integer(pos[1], 0, 32767);
                CheckLayout(layouts, layout, x / 8 + 1, y / 8 + 1);
                if (season == "shared" && map.contains("winter"))
                    CheckLayout(layouts, Symbol(map.at("winter"), "MAP_DATA_"), x / 8 + 1, y / 8 + 1);
                std::cout << "    [" << key << "] = { " << item << ", " << id << ", " << x << ", " << y << " },\n";
            }
        }
    }
    if (!seasons.empty())
        throw std::runtime_error("missing field item slot " + seasons.begin()->first);
}

// NPC tables are indexed by the native schedule selectors and by byte-sized actor cursors.
static Json const & Indexed(Json const & table, size_t i)
{
    return table.at(std::to_string(i));
}

static size_t Count(Json const & table, string const & kind, size_t maximum, bool allowEmpty = false)
{
    if (!table.is_object() || (!allowEmpty && table.empty()) || table.size() > maximum)
        throw std::runtime_error("invalid " + kind + " table");
    for (size_t i = 0; i < table.size(); ++i)
        if (!table.contains(std::to_string(i)))
            throw std::runtime_error("missing " + kind + " " + std::to_string(i));
    return table.size();
}

static string Facing(Json const & field)
{
    auto name = Symbol(field, "FACING_");
    if (name != "FACING_UP" && name != "FACING_DOWN" && name != "FACING_LEFT" && name != "FACING_RIGHT")
        throw std::runtime_error("invalid direction: " + name);
    return name;
}

static bool UsesSpeed(Json const & path)
{
    auto movement = path.at("movement").get<string>();
    if (movement != "timed" && movement != "speed")
        throw std::runtime_error("unknown movement: " + movement);
    return movement == "speed";
}

static void WriteScheduleMembers(Json const & choices, Json const & schedules, Json const & paths)
{
    std::cout << "    ScheduleInfo descriptor;\n"
              << "    Schedule const * const table_choices[" << choices.size() << "];\n"
              << "    Schedule table_storage[" << schedules.size() << "];\n";
    for (size_t i = 0; i < schedules.size(); ++i)
        std::cout << "    ScheduleEntry entries_" << i << "[" << Count(Indexed(schedules, i), "entry", 255) << "];\n";
    std::cout << "    PathInfo payload_storage[" << paths.size() << "];\n";
    for (size_t i = 0; i < paths.size(); ++i) {
        auto const & path = Indexed(paths, i);
        size_t count = Count(path.at("points"), "point", 255, true);
        if (count)
            std::cout << "    PathPoint" << (UsesSpeed(path) ? 'B' : 'A') << " points_" << i << "[" << count << "];\n";
    }
}

static void WritePaths(string const & symbol, Json const & paths)
{
    std::cout << "    {\n" << std::boolalpha;
    for (size_t i = 0; i < paths.size(); ++i) {
        auto const & path = Indexed(paths, i);
        auto const & start = path.at("startPixels");
        if (!start.is_array() || start.size() != 2)
            throw std::runtime_error("expected two starting coordinates");
        std::cout << "        { ";
        if (path.at("points").empty()) {
            std::cout << "nullptr, 0";
        } else {
            string points = symbol + ".points_" + std::to_string(i);
            std::cout << points << ", ARRAY_COUNT(" << points << ")";
        }
        std::cout << ", " << Integer(start[0], -32768, 32767) << ", " << Integer(start[1], -32768, 32767)
                  << ", " << Symbol(path.at("map"), "MAP_") << ", " << Facing(path.at("facing"))
                  << ", " << UsesSpeed(path) << " },\n";
    }
    std::cout << "    },\n";

    for (size_t i = 0; i < paths.size(); ++i) {
        auto const & path = Indexed(paths, i);
        auto const & points = path.at("points");
        if (!Count(points, "point", 255, true))
            continue;
        std::cout << "    {\n";
        int previous = 0;
        for (size_t j = 0; j < points.size(); ++j) {
            auto const & point = Indexed(points, j);
            auto axis = point.at("axis").get<string>();
            if (axis != "x" && axis != "y")
                throw std::runtime_error("invalid axis: " + axis);
            int coord = Integer(point.at("coordinate"), -32768, 32767);
            std::cout << "        { ";
            if (UsesSpeed(path)) {
                std::cout << coord << ", " << Integer(point.at("speed"), 0, 65535)
                          << ", " << Integer(point.at("waitFrames"), 0, 65535) << ", " << Facing(point.at("facing"));
            } else {
                previous = Integer(point.at("instant"), previous + 1, 65535);
                std::cout << previous << ", " << coord;
            }
            std::cout << ", " << (axis == "y") << " },\n";
        }
        std::cout << "    },\n";
    }
}

static void CompileSchedule(string const & source, string const & region)
{
    auto data = ReadJson(source);
    auto const & choices = data.at("choices");
    auto const & schedules = data.at("schedules");
    auto const & paths = data.at("paths");
    Count(choices, "choice", 256);
    Count(schedules, "schedule", 65535);
    Count(paths, "path", 65535);
    if (region.empty()) {
        WriteScheduleMembers(choices, schedules, paths);
        return;
    }

    string symbol = Symbol(data.at("symbol"), "g");
    string selector = Symbol(data.at("selector"), "");
    std::cout << "extern \"C\" " << symbol.substr(1) << " const " << symbol << " = {\n"
              << "    { " << selector << ", ARRAY_COUNT(" << symbol << ".table_choices), " << symbol << ".table_choices },\n"
              << "    {\n";
    for (size_t i = 0; i < choices.size(); ++i) {
        auto const & id = Indexed(choices, i);
        if (id.is_null())
            std::cout << "        nullptr,\n";
        else
            std::cout << "        &" << symbol << ".table_storage[" << Integer(id, 0, schedules.size() - 1) << "],\n";
    }
    std::cout << "    },\n    {\n";
    for (size_t i = 0; i < schedules.size(); ++i) {
        string entries = symbol + ".entries_" + std::to_string(i);
        std::cout << "        { ARRAY_COUNT(" << entries << "), " << entries << " },\n";
    }
    std::cout << "    },\n";
    for (size_t i = 0; i < schedules.size(); ++i) {
        auto const & entries = Indexed(schedules, i);
        Count(entries, "entry", 255);
        std::cout << "    {\n";
        int last = -1;
        for (size_t j = 0; j < entries.size(); ++j) {
            auto const & entry = Indexed(entries, j);
            auto const & minute = entry.at("minute");
            auto const & selected = minute.is_object() ? minute.at(region) : minute;
            auto const & value = selected.is_string() && minute.is_object() ? minute.at(selected.get<string>()) : selected;
            // Day starts at 06:00. Timed waypoints are relative to this entry.
            last = Integer(value, last + 1, 1439);
            int path = Integer(entry.at("path"), 0, paths.size() - 1);
            std::cout << "        { " << last << ", &" << symbol << ".payload_storage[" << path << "] },\n";
        }
        std::cout << "    },\n";
    }
    WritePaths(symbol, paths);
    std::cout << "};\n";
}

static string Pair(Json const & values, int maxX, int maxY)
{
    if (!values.is_array() || values.size() != 2)
        throw std::runtime_error("expected an x,y pair");
    return std::to_string(Integer(values[0], 0, maxX)) + ", " + std::to_string(Integer(values[1], 0, maxY));
}

static void WriteRectangle(Json const & rect, int maximum, bool inclusive)
{
    if (!rect.is_array() || rect.size() != 4)
        throw std::runtime_error("expected a rectangle");
    int x = Integer(rect[0], 0, maximum);
    int y = Integer(rect[1], 0, maximum);
    std::cout << x << ", " << y << ", " << Integer(rect[2], x + !inclusive, maximum)
              << ", " << Integer(rect[3], y + !inclusive, maximum);
}

static void CompileTownMap(Json const & town, bool writeRegions)
{
    auto const & markers = town.at("markers");
    // Ordinary map IDs index the lookup directly. Each mine shares one fallback.
    std::ifstream header("include/constants/maps.h");
    std::regex mapId(R"(^\s*(MAP_\w+)\s*=\s*(0x[0-9a-fA-F]+))");
    std::vector<string> maps;
    std::smatch match;
    string line;
    while (std::getline(header, line)) {
        if (!std::regex_search(line, match, mapId))
            continue;
        if (match[1] == "MAP_SPRING_MINE_FLOOR_0")
            break;
        if (std::stoul(match[2], nullptr, 0) != maps.size())
            throw std::runtime_error("map IDs must be contiguous");
        maps.push_back(match[1]);
    }
    if (maps.empty() || markers.size() != maps.size() + 2)
        throw std::runtime_error("town map marker count does not match map IDs");

    // Native subtable order differs from the map ID order.
    std::vector<string> order;
    for (auto const & name : town.at("regionOrder")) {
        string map = Symbol(name, "MAP_");
        if (std::find(order.begin(), order.end(), map) != order.end())
            throw std::runtime_error("duplicate town map region table: " + map);
        Count(markers.at(map).at("regions"), "marker region", 65535);
        order.push_back(map);
    }

    if (writeRegions) {
        std::cout << "TownMapAreaBoundsTables const gTownMapAreaBounds = {\n";
        for (auto const & map : order) {
            auto const & regions = markers.at(map).at("regions");
            std::cout << "    {\n";
            for (size_t i = 0; i < regions.size(); ++i) {
                auto const & area = Indexed(regions, i);
                std::cout << "        { ";
                WriteRectangle(area.at("boundsPixels"), 65535, false);
                std::cout << ", { " << Pair(area.at("positionPixels"), 255, 255) << " } },\n";
            }
            std::cout << "        { 0, 0, 0, 0, { 0, 0 } },\n    },\n";
        }
        std::cout << "};\n";
        return;
    }

    auto const & hotspots = town.at("hotspots");
    Count(hotspots, "hotspot", 255);
    std::cout << "TownMapHotspot const gTownMapHotspots[" << hotspots.size() << "] = {\n";
    for (size_t i = 0; i < hotspots.size(); ++i) {
        auto const & row = Indexed(hotspots, i);
        std::cout << "    { " << Symbol(row.at("primaryText"), "gText_") << ", "
                  << Symbol(row.at("alternateText"), "gText_") << ", " << Symbol(row.at("map"), "MAP_")
                  << ", " << Pair(row.at("destinationPixels"), 65535, 65535) << ", ";
        WriteRectangle(row.at("cursorBounds"), 255, true);
        std::cout << " },\n";
    }
    std::cout << "};\n\nstruct TownMapAreaBoundsTables\n{\n";
    for (auto const & map : order)
        std::cout << "    TownMapAreaBounds area_" << map << "[" << markers.at(map).at("regions").size() + 1 << "];\n";
    std::cout << "};\nextern \"C\" TownMapAreaBoundsTables const gTownMapAreaBounds;\n\n"
              << "TownMapAreaLookup const gTownMapAreaLookup[TOWN_MAP_AREA_LOOKUP_COUNT] = {\n";
    for (auto const & map : maps) {
        auto const & row = markers.at(map);
        bool hasRegions = std::find(order.begin(), order.end(), map) != order.end();
        if (hasRegions != row.contains("regions"))
            throw std::runtime_error(map + ": check regionOrder");
        std::cout << "    { { " << Pair(row.at("positionPixels"), 255, 255) << " }, "
                  << (hasRegions ? "gTownMapAreaBounds.area_" + map : "nullptr") << " },\n";
    }
    std::cout << "};\n";
    for (auto name : {"MAP_SPRING_MINE_FLOOR_0", "MAP_LAKE_MINE_FLOOR_0"}) {
        auto const & row = markers.at(name);
        std::cout << "\nTownMapAreaLookup const " << Symbol(row.at("symbol"), "gTownMapAreaLookupFallback_")
                  << " = { { " << Pair(row.at("positionPixels"), 255, 255) << " }, nullptr };\n";
    }
}

static void CompileFarmMap(Json const & farm, bool writeBuildings)
{
    if (!writeBuildings) {
        auto const & origins = farm.at("indoorMarkerOrigins");
        for (auto map : {"MAP_FARMHOUSE", "MAP_CHICKEN_COOP", "MAP_BARN", "MAP_HORSE_STABLE"})
            std::cout << "    { " << Pair(origins.at(map), 511, 351) << " },\n";
        return;
    }

    std::map<string, string> resources;
    std::ifstream input("src/farm_map_graphics.c");
    std::regex tilemap(R"re((gFarmMap\w+Tilemap)\[\].*INCBIN_U16\("([^"]+)"\))re");
    std::smatch match;
    string line;
    while (std::getline(input, line))
        if (std::regex_search(line, match, tilemap))
            resources.emplace(match[1], match[2]);

    auto const & buildings = farm.at("buildings");
    for (auto const & id : {"MAP_FARMHOUSE", "MAP_CHICKEN_COOP", "MAP_BARN"}) {
        auto const & levels = buildings.at(id);
        string map = id;
        string name = map == "MAP_FARMHOUSE" ? "FarmHouse" : map == "MAP_CHICKEN_COOP" ? "Coop" : "Barn";
        if (levels.size() != (map == "MAP_FARMHOUSE" ? 3u : 2u))
            throw std::runtime_error("expected all upgrade levels for " + map);
        std::cout << "FarmMapScreenBuildingPreview const gFarmMapScreen" << name << "Previews[] = {\n";
        for (size_t i = 0; i < levels.size(); ++i) {
            auto const & level = Indexed(levels, i);
            auto const & size = level.at("sizeTiles");
            if (!size.is_array() || size.size() != 2)
                throw std::runtime_error("expected width and height for " + map);
            int w = Integer(size.at(0), 1, 64);
            int h = Integer(size.at(1), 1, 44);
            for (auto season : {"normal", "winter"}) {
                string resource = Symbol(level.at(season), "gFarmMap");
                std::ifstream image(resources.at(resource), std::ios::binary | std::ios::ate);
                if (!image || image.tellg() != w * h * 2)
                    throw std::runtime_error(resource + ": preview size does not match tilemap");
            }
            std::cout << "    { { " << Symbol(level.at("normal"), "gFarmMap") << ", "
                      << Symbol(level.at("winter"), "gFarmMap") << " }, "
                      << Pair(level.at("originTiles"), 64 - w, 44 - h) << ", " << w << ", " << h << ", 0 },\n";
        }
        std::cout << "};\n";
    }
}

static void CompileRelocations(Json const & house, Layouts const & layouts, bool declarations)
{
    struct Level {
        string layout;
        string symbol;
    };
    Level const levels[] = {
        { "MAP_DATA_FARMHOUSE", "gFarmHouseOriginalRelocationPositions" },
        { "MAP_DATA_FARMHOUSE_UPGRADE_1", "gFarmHouseFirstExtensionRelocationPositions" },
        { "MAP_DATA_FARMHOUSE_UPGRADE_2", "gFarmHouseSecondExtensionRelocationPositions" },
    };
    for (auto const & level : levels) {
        auto const & points = house.at(level.layout);
        size_t count = Count(points, "relocation position", 65535);
        if (declarations) {
            std::cout << "extern FarmHouseEntityPosition const " << level.symbol << "[" << count << "];\n";
        } else {
            auto const & layout = layouts.at(level.layout);
            int x = layout.at("width").get<int>() * 8 - 1;
            int y = layout.at("height").get<int>() * 8 - 1;
            std::cout << "FarmHouseEntityPosition const " << level.symbol << "[] = {\n";
            for (size_t i = 0; i < count; ++i)
                std::cout << "    { " << Pair(Indexed(points, i), x, y) << " },\n";
            std::cout << "};\n";
        }
    }
}

static void CompileAnimations(int count, char ** files)
{
    std::map<string, Json> animations;
    for (int i = 0; i < count; ++i) {
        auto table = ReadJson(files[i]);
        for (auto const & entry : table.items()) {
            string name = Symbol(entry.key(), "g");
            if (!animations.emplace(name, entry.value()).second)
                throw std::runtime_error("duplicate animation: " + name);
        }
    }

    // The beach surf and church animations interleave in declaration order.
    std::ifstream header("include/field_render_farm_house_data.hh");
    std::regex declaration(R"(^\s*extern\s+FarmHouseTilePatchAnimationDescriptor\s+const\s+(\w+)\s*;)");
    string line;
    std::smatch match;
    while (std::getline(header, line)) {
        if (!std::regex_search(line, match, declaration))
            continue;
        auto it = animations.find(match[1]);
        if (it == animations.end())
            continue;
        auto const & row = it->second;
        // The elapsed-frame counter is one byte even though the duration is a halfword.
        std::cout << "FarmHouseTilePatchAnimationDescriptor const " << it->first << " = {\n"
                  << "    { " << Integer(row.at("destinationTile"), 0, 1023)
                  << ", &" << Symbol(row.at("frames"), "g") << ".header }, "
                  << Integer(row.at("frameDuration"), 1, 255) << ",\n};\n";
        animations.erase(it);
    }
    if (!animations.empty())
        throw std::runtime_error("undeclared animation: " + animations.begin()->first);
}

static void WriteNotice(string const & source)
{
    std::cout << "// Automatically generated by mapcompiler. Do not edit this file.\n"
              << "// Edit " << source << " instead.\n\n";
}

int main(int argc, char ** argv)
{
    string source = "data/maps/registry.json";
    try {
        if (argc >= 3 && string(argv[1]) == "animations") {
            source = "map animations";
            WriteNotice("data/maps/*/animations.json");
            CompileAnimations(argc - 2, argv + 2);
            return 0;
        }
        if (argc == 3) {
            string action = argv[1];
            if (action == "town_map" || action == "town_regions") {
                source = argv[2];
                WriteNotice(source);
                CompileTownMap(ReadJson(source), action == "town_regions");
                return 0;
            }
            if (action == "farm_markers" || action == "farm_buildings") {
                source = argv[2];
                WriteNotice(source);
                CompileFarmMap(ReadJson(source), action == "farm_buildings");
                return 0;
            }
        }
        if ((argc == 3 || argc == 4) && string(argv[1]) == "schedule") {
            source = argv[2];
            WriteNotice(source);
            CompileSchedule(source, argc == 4 ? argv[3] : "");
            return 0;
        }
        if (argc == 3 && string(argv[1]) == "scene") {
            source = argv[2];
            WriteNotice(source);
            Json scene = ReadJson(source);
            if (scene.contains("gridSymbol")) {
                auto const & rows = scene.at("grid");
                if (!rows.is_array() || rows.empty() || rows[0].empty())
                    throw std::runtime_error("empty scene terrain");
                WriteTerrain(scene, rows[0].size(), rows.size(), "");
            } else {
                CompileScene(scene);
            }
            return 0;
        }
        Layouts layouts = ReadLayouts();
        if (argc == 4 && string(argv[1]) == "relocation") {
            source = argv[2];
            WriteNotice(source);
            CompileRelocations(ReadJson(source), layouts, string(argv[3]) == ".hh");
        } else if (argc == 2 && string(argv[1]) == "layouts") {
            WriteNotice("data/maps/registry.json and data/maps/*/layouts/*/layout.json");
            CompileLayouts(layouts);
        } else if (argc >= 2 && string(argv[1]) == "placements") {
            std::vector<Json> scenes;
            std::map<string, Json> terrains;
            for (int i = 2; i < argc; ++i) {
                source = argv[i];
                Json record = ReadJson(source);
                if (record.contains("gridSymbol")) {
                    string grid = Symbol(record.at("gridSymbol"), "g");
                    if (!terrains.emplace(grid, std::move(record)).second)
                        throw std::runtime_error("duplicate scene terrain " + grid);
                } else {
                    scenes.push_back(std::move(record));
                }
            }
            source = "scene placements";
            WriteNotice("data/maps/*/scenes/*.json");
            CompilePlacements(layouts, scenes, terrains);
        } else if (argc == 2 && string(argv[1]) == "locations") {
            WriteNotice("data/maps/registry.json and data/maps/*/map.json");
            CompileLocations(layouts);
        } else if (argc >= 2 && string(argv[1]) == "fishing") {
            WriteNotice("data/maps/*/fishing.json");
            source = "fishing areas";
            CompileFishing(layouts, argc - 2, argv + 2);
        } else if (argc >= 2 && string(argv[1]) == "field-items") {
            WriteNotice("data/maps/*/field_items.json");
            source = "field items";
            CompileFieldItems(layouts, argc - 2, argv + 2);
        } else if (argc == 4 && string(argv[1]) == "terrain") {
            source = argv[2];
            WriteNotice(source);
            CompileTerrain(layouts, source, argv[3]);
        } else {
            WriteNotice("data/maps/*/doors/*.json");
            std::set<string> ids;
            for (int i = 1; i < argc; ++i) {
                source = argv[i];
                CompileDoor(source, layouts, ids);
            }
        }
    } catch (std::exception const & error) {
        std::cerr << source << ": " << error.what() << '\n';
        return 1;
    }
}
