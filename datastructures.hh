// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <tuple>
#include <utility>
#include <limits>
#include <functional>
#include <source_location>
//#include <unordered_set>
#include <unordered_map>


// Types for IDs
using PlaceID = long long int;
using AreaID = long long int;
using Name = std::string;
using WayID = std::string;

// Return values for cases where required thing was not found
PlaceID const NO_PLACE = -1;
AreaID const NO_AREA = -1;
WayID const NO_WAY = "!!No way!!";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "!!NO_NAME!!";

// Enumeration for different place types
// !!Note since this is a C++11 "scoped enumeration", you'll have to refer to
// individual values as PlaceType::SHELTER etc.
enum class PlaceType { OTHER=0, FIREPIT, SHELTER, PARKING, PEAK, BAY, AREA, NO_TYPE };

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for a distance (in metres)
using Distance = int;

// Return value for cases where Duration is unknown
Distance const NO_DISTANCE = NO_VALUE;



// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // Estimate of performance: θ(1).
    // Short rationale for estimate: unordered_map member function size() is uded to determine number of places.
    // size() is always constant time according to cppreference.com
    //https://en.cppreference.com/w/cpp/container/unordered_map/size.html
    int place_count();

    // Estimate of performance: θ(n_1 + n_2 + n_3+ n_4), where n_x is number of elements in x container.
    // Short rationale for estimate: clear 4 std::unordered_maps containing likely different number of elements.
    void clear_all();

    // Estimate of performance: θ(n), where n is the size of container.
    // Short rationale for estimate: for each pair in places_ key is added to
    // vector using push_back(). Inserting to the end of vector is always constant if vector size
    // is not increased.
    // Vector size is set to places_ size before iteration to avoid memory reallocation.
    std::vector<PlaceID> all_places();

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: inserting one element to unordered_map is
    // on average O(1) according to cppreference.com
    // https://en.cppreference.com/w/cpp/container/unordered_map/insert.html
    bool add_place(PlaceID id, Name const& name, PlaceType type, Coord xy);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from places using find(id). This is constant on average and
    // linear on the size of container in worst case.
    // https://en.cppreference.com/w/cpp/container/unordered_map/find.html
    std::pair<Name, PlaceType> get_place_name_type(PlaceID id);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from places using find(id). This is constant on average and
    // linear on the size of container in worst case.
    // https://en.cppreference.com/w/cpp/container/unordered_map/find.html
    Coord get_place_coord(PlaceID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(2n + nlog(n).
    // Short rationale for estimate: std::sort applied to vector once and vector of n
    // elements constructd twice.
    std::vector<PlaceID> places_alphabetically();

    // Estimate of performance: O(2n + nlog(n).
    // Short rationale for estimate: std::sort applied to vector once and vector of n
    // elements constructd twice.
    // std::hypot() applied 2*O(nlog(n)) times.
    std::vector<PlaceID> places_coord_order();

    // Estimate of performance: θ(n), where n is size of container places_.
    // Short rationale for estimate: every element in container places_ is checked
    // and if name matches to name in element ID of element is pushed back to return vector.
    std::vector<PlaceID> find_places_name(Name const& name);

    // Estimate of performance: θ(n), where n is size of container places_.
    // Short rationale for estimate: every element in container places_ is checked
    // and if type matches to type in element ID of element is pushed back to return vector.
    std::vector<PlaceID> find_places_type(PlaceType type);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from places using find(id). This is constant on average and
    // linear on the size of container in worst case.
    // https://en.cppreference.com/w/cpp/container/unordered_map/find.html
    bool change_place_name(PlaceID id, Name const& newname);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: inserting one element to unordered_map is
    // on average O(1) according to cppreference.com
    // https://en.cppreference.com/w/cpp/container/unordered_map/insert.html
    bool add_area(AreaID id, Name const& name, std::vector<Coord> coords);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from areas_ using find(id). This is constant on average and
    // linear on the size of container in worst case.
    // https://en.cppreference.com/w/cpp/container/unordered_map/find.html
    Name get_area_name(AreaID id);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from areas_ using find(id). This is constant on average and
    // linear on the size of container in worst case.
    // https://en.cppreference.com/w/cpp/container/unordered_map/find.html
    std::vector<Coord> get_area_coords(AreaID id);

    // Estimate of performance: θ(n), where n is the size of container.
    // Short rationale for estimate: for each pair in areas_ key is added to
    // vector using push_back(). Inserting to the end of vector is always constant if vector size
    // is not increased.
    // Vector size is set to areas_ size before iteration to avoid memory reallocation.
    std::vector<AreaID> all_areas();

    // Estimate of performance: average case O(1), worst case O(2n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from areas_ using find(id). This is done twice. This is constant on average and
    // linear on the size of container in worst case.
    bool add_subarea_to_area(AreaID id, AreaID parentid);

    // Estimate of performance: average case O(1), worst case O(n*(i+1)), where n is size of the container
    // and i is number of recursions performed.
    // Short rationale for estimate: correct pair is searched from areas_ once in main
    // function and once for each recusion in recursive function. For example if area
    // has 1 direct parent and 2 undirect parents areas_.find() is called 4 times
    std::vector<AreaID> subarea_in_areas(AreaID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance:
    // Short rationale for estimate: for each recursion subAreaIDs are inserted to vector using std::insert()
    // this linear in the number of elements in vector aftere insertion happens or linear in the number of elements inserted.
    // correct pairs are searched from areas_ using find() once in main function and 1 + sum of subareas found on each recusion level.
    std::vector<AreaID> all_subareas_in_area(AreaID id);

    // Estimate of performance: O(n), where n is total number of places
    // Short rationale for estimate: std::nth_element is O(n) and std::sort is only applie to
    // Vector of lenght 3.
    std::vector<PlaceID> places_closest_to(Coord xy, PlaceType type);

    // Estimate of performance: average case O(1), worst case O(n)
    // Short rationale for estimate: std::unordered_map::erase is this
    // According to cppreference
    bool remove_place(PlaceID id);

    // Estimate of performance: O(n1 + n2) where n1 and n2 are lengths of path1 and path2
    // Short rationale for estimate: paths are contructed recursively and comparing them is linear
    // base on their lenths.
    AreaID common_area_of_subareas(AreaID id1, AreaID id2);

    // Estimate of performance: θ(n), where n is size of the ocntainer.
    // Short rationale for estimate: clear std::unordered_map with clear().
    void clear_ways();

    // Estimate of performance: θ(n), where n is the size of container.
    // Short rationale for estimate: for each pair in ways_ key is added to
    // vector using push_back(). Inserting to the end of vector is always constant if vector size
    // is not increased.
    // Vector size is set to places_ size before iteration to avoid memory reallocation.
    std::vector<WayID> all_ways();

    // Estimate of performance: average O(1), worst case O(n1 + n2), where n1 and n2 are sizes
    // Of 2 containers we need element access of.
    // Short rationale for estimate: Elements are inserted to two different std::unordered_map:s.
    bool add_way(WayID id, std::vector<Coord> coords);

    // Estimate of performance: average case O(1), worst case O(n), where n is size of the container.
    // Short rationale for estimate: correct pair is searched from ways_ using find(id). This is constant on average and
    // linear on the size of container in worst case.
    std::vector<Coord> get_way_coords(WayID id);

    // Estimate of performance: Average O(1+n_w), worst case O(n+ n_w) where n_w is number of roads from xy
    // and n is size of std::unordered_map adjasency_.
    // Short rationale for estimate: std::unorded_map::find is linear on average.
    std::vector<std::pair<WayID, Coord>> ways_from(Coord xy);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: average case O(V+E), where V is number of vertices and E is number of edges.
    //                          worst case searching from adjsency_ takes O(N) for each search
    // Short rationale for estimate: BFS checks each vertex and each edge at most one time.
    std::vector<std::tuple<Coord, WayID, Distance>> route_any(Coord fromxy, Coord toxy);

    // Estimate of performance: O(n1 + n2), where n1 and n2 are lengths of adjasency lists from endpoints.
    // Short rationale for estimate: Remove whole vertex or only way. All operatins are linear to length the lists.
    bool remove_way(WayID id);

    // Estimate of performance: average case O(V+E), where V is number of vertices, E is number of edges.
    //                          worst case searching from adjsency_ takes O(N) for each search.
    // Short rationale for estimate: BFS checks each vertex and each edge at most one time.
    std::vector<std::tuple<Coord, WayID, Distance>> route_least_crossroads(Coord fromxy, Coord toxy);

    // Estimate of performance: average case O(V+E)
    //                          worst case searching from adjsency_ takes O(N) for each search
    // Short rationale for estimate: DFS checks each vertex and each edge at most one time.
    std::vector<std::tuple<Coord, WayID>> route_with_cycle(Coord fromxy);

    // Estimate of performance: O((V + E) log V) where V is number of vertices and E is number of edges
    // Short rationale for estimate: for each vertex and each edge priority queue push and pop operations
    // are performed at most one time and they are O(log(V)).
    std::vector<std::tuple<Coord, WayID, Distance>> route_shortest_distance(Coord fromxy, Coord toxy);

    // The operation below is a bonus operation (a little more challenging and probably requires googling for an algorithm)

    // Estimate of performance:
    // Short rationale for estimate:
    Distance trim_ways();

private:
    // Add stuff needed for your class implementation here

    struct PlaceInfo
    {
        Name name = NO_NAME;
        PlaceType type = PlaceType::NO_TYPE;
        Coord coord;
    };

    struct AreaInfo
    {
        Name name = NO_NAME;
        std::vector<Coord> coords = {};
        AreaID parentArea = NO_AREA;
        std::vector<AreaID> subAreaIDs = {};
    };

    struct Edge
    {
        Coord vertex = NO_COORD;
        WayID way = NO_WAY;

    };

    struct Parent_sub_area
    {
        AreaID parentAreaID = NO_AREA;
        AreaID subAreaID = NO_AREA;
    };

    struct coord_colour

    //colour coding 0=white, 1=gray, 2=black
    {
        Coord coord = NO_COORD;
        int colour = 0;
    };

    // unordered_map to store pairs PlaceID, PlaceInfo
    std::unordered_map<PlaceID, PlaceInfo> places_;

    // unordered_map to store pairs AreadID, AreaInfo
    std::unordered_map<AreaID, AreaInfo> areas_;

    // adjasensy list for ways and way id's
    std::unordered_map<Coord, std::vector<Edge>, CoordHash> adjasency_;

    // unordered_map to store pairs WayID, Coords.
    std::unordered_map<WayID, std::vector<Coord>> ways_;

    // euclidean distance from origo
    Distance euclidean_distance_from_origin(const Coord& xy);

    // euclidean distance between coords a and b
    Distance euclidean_distance_a_b(std::pair<Coord, Coord> coordPair);

    // way distance between endpoints
    Distance way_distance(WayID way);

    int find_root(int x, std::vector<int> parent);

    // compare coords return true if a is "smaller" than b
    bool smaller_coord(const Coord& a, const Coord& b, const Coord& comparePoint = {0, 0});

    void recursive_add_parent_AreaID_to_vector(std::vector<AreaID>& parentAreas, AreaID id);

    void recursive_add_sub_AreaID_to_vector(std::vector<AreaID>& subAreas, AreaID id);

    void add_way_to_adjasency_(WayID id, const std::vector<Coord>& coords);

    void recursive_add_parentA_subA_to_vec(AreaID subAreaID, std::vector<Parent_sub_area>& parentA_subA_vec);



};

#endif // DATASTRUCTURES_HH
