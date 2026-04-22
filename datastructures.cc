// Datastructures.cc

#include "datastructures.hh"

#include <random>

#include <cmath>

#include <queue>

#include <stack>

#include <unordered_set>



std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{
    // Write any initialization you need here
}

Datastructures::~Datastructures()
{
    // Write any cleanup you need here
}

int Datastructures::place_count()
{
    return places_.size();
}

void Datastructures::clear_all()
{
    places_.clear();
    areas_.clear();
    clear_ways();
    adjasency_.clear();
}

std::vector<PlaceID> Datastructures::all_places()
{
    std::vector<PlaceID> placeIDVec;
    placeIDVec.reserve(places_.size());
    for (const auto &pair : places_){
        placeIDVec.push_back(pair.first);
    }
    return placeIDVec;

}

bool Datastructures::add_place(PlaceID id, const Name& name, PlaceType type, Coord xy)
{
    return places_.insert({id, {name, type, xy}}).second;
}

std::pair<Name, PlaceType> Datastructures::get_place_name_type(PlaceID id)
{
    const auto it = places_.find(id);
    if (it == places_.end()) {
        return {NO_NAME, PlaceType::NO_TYPE};
    }

    return {it->second.name, it->second.type};
}

Coord Datastructures::get_place_coord(PlaceID id)
{
    const auto it = places_.find(id);
    if (it == places_.end()) {
        return NO_COORD;
    }
    return it->second.coord;

}

std::vector<PlaceID> Datastructures::places_alphabetically()
{

    auto reqSpace = places_.size();
    std::vector<PlaceID> sortedPlaceIDVec;

    if (reqSpace == 0) {return sortedPlaceIDVec;}

    sortedPlaceIDVec.reserve(reqSpace);
    std::vector<std::pair<PlaceID, Name>> idNamePairVec;
    idNamePairVec.reserve(reqSpace);
    for (const auto &pair : places_) {
        idNamePairVec.emplace_back(pair.first, pair.second.name);
    }

    std::sort(idNamePairVec.begin(),idNamePairVec.end(),
              [](const auto& a, const auto& b) {return a.second < b.second;});

    for (const auto &pair : idNamePairVec) {
        sortedPlaceIDVec.push_back(pair.first);
    }

    return sortedPlaceIDVec;

}

std::vector<PlaceID> Datastructures::places_coord_order()
{
    auto reqSpace = places_.size();
    std::vector<PlaceID> sortedPlaceIDVec;

    if (reqSpace == 0) {return sortedPlaceIDVec;}

    std::vector<std::pair<PlaceID, Coord>> idCoordPairVec;
    idCoordPairVec.reserve(reqSpace);
    for (const auto &pair : places_) {
        idCoordPairVec.emplace_back(pair.first, pair.second.coord);
    }

    std::sort(idCoordPairVec.begin(), idCoordPairVec.end(),
              [this](const auto& a, const auto& b) {return smaller_coord(a.second, b.second);});

    for (const auto &pair : idCoordPairVec) {
        sortedPlaceIDVec.push_back(pair.first);
    }

    return sortedPlaceIDVec;

}

std::vector<PlaceID> Datastructures::find_places_name(Name const& name)
{
    std::vector<PlaceID> placeIDWithNameVec;

    for (const auto& pair : places_) {
        if (pair.second.name == name) {
            placeIDWithNameVec.push_back(pair.first);
        }
    }
    return placeIDWithNameVec;
}

std::vector<PlaceID> Datastructures::find_places_type(PlaceType type)
{
    std::vector<PlaceID> placeIDWithTypeVec;

    for (const auto& pair : places_) {
        if (pair.second.type == type) {
            placeIDWithTypeVec.push_back(pair.first);
        }
    }
    return placeIDWithTypeVec;
}

bool Datastructures::change_place_name(PlaceID id, const Name& newname)
{
    const auto it = places_.find(id);
    if (it == places_.end()) {
        return false;
    }
    it->second.name = newname;
    return true;
}

bool Datastructures::add_area(AreaID id, const Name &name, std::vector<Coord> coords)
{
    return areas_.insert({id, {name, coords}}).second;
}

Name Datastructures::get_area_name(AreaID id)
{
    const auto it = areas_.find(id);
    if (it == areas_.end()) {
        return NO_NAME;
    }
    return it->second.name;
}

std::vector<Coord> Datastructures::get_area_coords(AreaID id)
{
    const auto it = areas_.find(id);
    if (it == areas_.end()) {
        return std::vector<Coord> {NO_COORD};
    }
    return it->second.coords;
}

std::vector<AreaID> Datastructures::all_areas()
{
    std::vector<AreaID> areaIDVec;
    areaIDVec.reserve(areas_.size());
    for (const auto &pair : areas_){
        areaIDVec.push_back(pair.first);
    }
    return areaIDVec;
}

bool Datastructures::add_subarea_to_area(AreaID id, AreaID parentid)
{
    const auto it = areas_.find(id);

    if (it == areas_.end() or it->second.parentArea != NO_AREA) {
        return false;
    }

    const auto itParent = areas_.find(parentid);

    if (itParent == areas_.end()) {
        return false;
    }

    it->second.parentArea = parentid;
    itParent->second.subAreaIDs.push_back(id);

    return true;


}

std::vector<AreaID> Datastructures::subarea_in_areas(AreaID id)
{
    auto it = areas_.find(id);

    if (it == areas_.end()){
        return {NO_AREA};
    }

    std::vector<AreaID> parentAreas;

    recursive_add_parent_AreaID_to_vector(parentAreas, it->first);

    return parentAreas;
}


void Datastructures::recursive_add_parent_AreaID_to_vector(std::vector<AreaID>& parentAreas, AreaID id)
{
    const auto it = areas_.find(id);

    const auto parentID = it->second.parentArea;
    if (parentID == NO_AREA) { return; }

    parentAreas.push_back(parentID);

    recursive_add_parent_AreaID_to_vector(parentAreas, it->second.parentArea);


}



std::vector<AreaID> Datastructures::all_subareas_in_area(AreaID id)
{
    auto it = areas_.find(id);

    if (it == areas_.end()){
        return {NO_AREA};
    }

    std::vector<AreaID> subAreas;
    recursive_add_sub_AreaID_to_vector(subAreas, id);

    return subAreas;
}


void Datastructures::recursive_add_sub_AreaID_to_vector(std::vector<AreaID> &subAreas, AreaID id)
{
    auto it = areas_.find(id);

    if (it->second.subAreaIDs.empty()) { return; }

    subAreas.insert(subAreas.end(), it->second.subAreaIDs.begin(), it->second.subAreaIDs.end());

    for (const auto id : it->second.subAreaIDs) {

        recursive_add_sub_AreaID_to_vector(subAreas, id);
    }

}



std::vector<PlaceID> Datastructures::places_closest_to(Coord xy, PlaceType type)
{
    std::vector<std::pair<PlaceID, Coord>> placeIdCoordVec;


    if (type == PlaceType::NO_TYPE) {
        placeIdCoordVec.reserve(places_.size());
        for (auto& pair : places_) {
            placeIdCoordVec.emplace_back(pair.first, pair.second.coord);
        }

    }

    else {
        for (auto& pair :places_) {
            if (pair.second.type == type) {
                placeIdCoordVec.emplace_back(pair.first, pair.second.coord);
            }
        }
    }


    const auto i = placeIdCoordVec.size();
    auto beginIt = placeIdCoordVec.begin();
    auto endIt = placeIdCoordVec.end();

    switch (i) {
    case 0:

        return {};

    case 1:

        return {placeIdCoordVec.begin()->first};

    case 2:

        std::sort(beginIt, endIt,
                  [this, xy] (const auto& a, const auto& b) {return smaller_coord(a.second, b.second, xy);});
        return {beginIt->first, (beginIt + 1)->first};

    default:

        std::nth_element(beginIt, beginIt + 3, endIt,
                         [this, xy] (const auto& a, const auto& b) {return smaller_coord(a.second, b.second, xy);});

        std::sort(beginIt, beginIt + 3,
                  [this, xy] (const auto& a, const auto& b) {return smaller_coord(a.second, b.second, xy);});

        return {beginIt->first, (beginIt + 1)->first, (beginIt + 2)->first};


    }

    std::vector<PlaceID> sortedIDVec;

    for (const auto& pair : placeIdCoordVec) {
        sortedIDVec.push_back(pair.first);
    }
    return sortedIDVec;


}

bool Datastructures::remove_place(PlaceID id)
{
    return places_.erase(id);
}

AreaID Datastructures::common_area_of_subareas(AreaID id1, AreaID id2)
{
    auto areaIt1 = areas_.find(id1);
    auto areaIt2 = areas_.find(id2);
    auto areaEndIt = areas_.end();

    if (areaIt1 == areaEndIt or areaIt2 == areaEndIt) { return NO_AREA; }

    //if (areaIt1->second.parentArea == areaIt2->second.parentArea) { return NO_AREA;}

    std::vector<Parent_sub_area> path1;
    std::vector<Parent_sub_area> path2;

    recursive_add_parentA_subA_to_vec(id1, path1);
    recursive_add_parentA_subA_to_vec(id2, path2);

    AreaID common_area = NO_AREA;

    //advance past always common parent NO_AREA
    auto rBeginP1 = path1.rbegin() + 1;
    auto rEndP1 = path1.rend();

    auto rBeginP2 = path2.rbegin() + 1;
    auto rEndP2 = path2.rend();


    while (rBeginP1 != rEndP1 and rBeginP2 != rEndP2) {
        if (rBeginP1->parentAreaID != rBeginP2->parentAreaID) { break; }

        common_area = rBeginP1->parentAreaID;
        rBeginP1++;
        rBeginP2++;
    }

    return common_area;




}

void Datastructures::recursive_add_parentA_subA_to_vec(
    AreaID subAreaID, std::vector<Parent_sub_area>& parentA_subA_vec)
{
    if (areas_.contains(subAreaID)) {

        auto areaInfoIt = areas_.find(subAreaID);
        AreaID parentA = areaInfoIt->second.parentArea;

        parentA_subA_vec.push_back({parentA, subAreaID});

        recursive_add_parentA_subA_to_vec(parentA, parentA_subA_vec);
    }

    return;

}

void Datastructures::clear_ways()
{
    ways_.clear();
    adjasency_.clear();
}

std::vector<WayID> Datastructures::all_ways()
{
    std::vector<WayID> wayIDVec;
    wayIDVec.reserve(areas_.size());
    for (const auto &pair : ways_){
        wayIDVec.push_back(pair.first);
    }
    return wayIDVec;
}

bool Datastructures::add_way(WayID id, std::vector<Coord> coords)
{
    if (ways_.insert({id, coords}).second) {
        add_way_to_adjasency_(id, coords);
        return true;
    }
    return false;
}

void Datastructures::add_way_to_adjasency_(WayID id, const std::vector<Coord>& coords)
{

    const Coord& startPoint = coords.front();
    const Coord& endPoint   = coords.back();

    // Avoid adding ducplicates to adjasency_ if way is a loop.
    if (startPoint == endPoint) {
        adjasency_[startPoint].emplace_back(Edge{endPoint, id});
        return;
    }

    adjasency_[startPoint].emplace_back(Edge{endPoint, id});
    adjasency_[endPoint].emplace_back(Edge{startPoint, id});
}




std::vector<Coord> Datastructures::get_way_coords(WayID id)
{
    const auto it = ways_.find(id);
    if(it == ways_.end()) {
        return {NO_COORD};
    }
        return it->second;
    }


std::vector<std::pair<WayID, Coord>> Datastructures::ways_from(Coord xy)
{
    std::vector<std::pair<WayID, Coord>> waysFromXY = {};

    const auto it = adjasency_.find(xy);
    if ( it == adjasency_.end()) { return waysFromXY; }

    for (const Edge& edge : it->second) {
        waysFromXY.emplace_back(edge.way, edge.vertex);
    }
    return waysFromXY;
}

std::vector<std::tuple<Coord, WayID, Distance> > Datastructures::route_any(Coord fromxy, Coord toxy)
{

    auto itFrom = adjasency_.find(fromxy);
    auto itTo = adjasency_.find(toxy);

    // Invalid vertices.
    if ( itFrom == adjasency_.end() or itTo == adjasency_.end()) {
        return {{NO_COORD, NO_WAY, NO_DISTANCE}};
    }

    std::queue<Coord> q;
    std::unordered_map<Coord, Edge, CoordHash> traversed;

    q.push(fromxy);
    traversed.insert({fromxy, {NO_COORD, NO_WAY}});

    // Iterate trough coords inside queue until queue is empty.
    while (!q.empty()) {

        Coord currentXY = q.front();
        q.pop();

        // Stop if destination coord is found.
        if (currentXY == toxy) { break; }

        // Iterate trough all edges of current vertex and add them to traversed.
        // Traversed consists of pairs, where first is endpoint vertex and second is way id and startpoint vertex.
        for ( const auto& edge : adjasency_[currentXY]) {

            Coord nextVertex = edge.vertex;

            if (!traversed.contains(nextVertex)) {

                traversed[nextVertex] = {currentXY, edge.way};
                q.push(nextVertex);
            }
        }


    }

    // reverse route between a and b without distance.
    std::vector<std::tuple<Coord, WayID, Distance>> reverseRoute;

    //no route
    if (!traversed.contains(toxy)) {
        return {};
    }

    //form route end to start without distance

    auto currentxyIt = traversed.find(toxy);

    Edge edgeToPrevious = currentxyIt->second;

    auto traversedEndIt = traversed.end();

    auto fromxyIt = traversed.find(fromxy);

    while (currentxyIt != fromxyIt) {

        //return empty vector incase there is somethins wrong with traversed data.
        if (currentxyIt == traversedEndIt or fromxyIt == traversedEndIt) {
            return {};
        }

        reverseRoute.emplace_back(currentxyIt->first, currentxyIt->second.way, 0);

        currentxyIt = traversed.find(currentxyIt->second.vertex);



    }

    reverseRoute.emplace_back(fromxy, NO_WAY, 0);

    //correct route with distances

    Distance travelledDistance = 0;
    std::vector<std::tuple<Coord, WayID, Distance>> correctRoute;
    const auto reverseRouteRendIt = reverseRoute.rend();

    for ( auto reverseIt = reverseRoute.rbegin(); reverseIt != reverseRoute.rend(); ++reverseIt ) {

        const auto currentCoord = std::get<0>(*reverseIt);

        const auto wayToCC = std::get<1>(*reverseIt);

        const auto nextElemIt = reverseIt + 1;

        if ( wayToCC != NO_WAY) {
            travelledDistance = travelledDistance + way_distance(wayToCC);
        }

        if ( nextElemIt == reverseRouteRendIt) {
            correctRoute.emplace_back(currentCoord, NO_WAY, travelledDistance);
        }

        else {
            correctRoute.emplace_back(currentCoord, std::get<1>(*nextElemIt), travelledDistance);
        }

    }



    return correctRoute;



}

bool Datastructures::remove_way(WayID id)
{

    auto waycoords = get_way_coords(id);

    if (waycoords.front() == NO_COORD ) { return false; }

    const Coord endpoint1 = waycoords.front();
    const Coord endpoint2 = waycoords.back();

    auto vertex1 = adjasency_.find(endpoint1);
    auto vertex2 = adjasency_.find(endpoint2);

    // Vertex1
    // Only one edge/way from vertex -> remove vertex from adjasency_.
    if (vertex1->second.size() == 1 ) {
        adjasency_.erase(vertex1);
    }

    // More than one edge/way from vertex -> only remove edge from vertex.
    else {
        for (auto it = vertex1->second.begin(); it != vertex1->second.end();) {
            if (it->way == id) {
                it = vertex1->second.erase(it);
            }
            else {
                ++it;
            }
        }
    }

    // Only one edge/way from vertex -> remove vertex from adjasency_.
    if (vertex2->second.size() == 1 ) {
        adjasency_.erase(vertex2);
    }

    // Vertex2
    // More than one edge/way from vertex -> only remove edge from vertex.
    else {
        for (auto it = vertex2->second.begin(); it != vertex2->second.end();) {
            if (it->way == id) {
                it = vertex2->second.erase(it);
            }
            else {
                ++it;
            }
        }
    }

    ways_.erase(id);
    return true;

}

std::vector<std::tuple<Coord, WayID, Distance> > Datastructures::route_least_crossroads(Coord fromxy, Coord toxy)
{
    return route_any(fromxy, toxy);
}

std::vector<std::tuple<Coord, WayID> > Datastructures::route_with_cycle(Coord fromxy)
{

    auto itFrom = adjasency_.find(fromxy);


    // Invalid vertex
    if  (itFrom == adjasency_.end()) {
        return {{NO_COORD, NO_WAY}};
    }

    //colour coding 0=white, 1=gray, 2=black
    std::unordered_map<Coord, int, CoordHash> colours;

    for (auto const& pair : adjasency_) {

        auto coord = pair.first;
        colours[coord] = 0;
    }




    std::stack<Coord> s;

    std::unordered_map<Coord, Coord, CoordHash> to_vertex_from_vertex;
    std::unordered_map<Coord, WayID, CoordHash> to_vertex_from_way;

    to_vertex_from_vertex[fromxy] = NO_COORD;
    to_vertex_from_way[fromxy] = NO_WAY;

    s.push(fromxy);

        while (!s.empty()) {

            auto u = s.top();


            if (colours[u] == 0) {
                colours[u] = 1;
                s.push(u);

                for (auto const& edge : adjasency_[u]) {

                    if (colours[edge.vertex] == 0) {
                        s.push(edge.vertex);
                        to_vertex_from_vertex[edge.vertex] = u;
                        to_vertex_from_way[edge.vertex] = edge.way;
                    }

                    else if (colours[edge.vertex] == 1) {


                        //prevent going backwards
                        if (to_vertex_from_vertex[u] == edge.vertex) {
                            continue;

                        }
                        else {


                        //from route backwards
                        std::vector<std::tuple<Coord, WayID>> route;

                        //route end
                        route.push_back({edge.vertex, NO_WAY});

                        //add second to last
                        route.push_back({u, edge.way});

                        //route form second to last
                        Coord curr = u;

                        while (to_vertex_from_vertex[curr] != NO_COORD) {
                            WayID way_to_curr = to_vertex_from_way[curr];
                            curr = to_vertex_from_vertex[curr];
                            route.push_back({curr, way_to_curr});
                        }

                        // reverse route
                        std::reverse(route.begin(), route.end());
                        return route;

                    }





                    }
                }
            }
            else  {
                colours[u] = 2;
                s.pop();
            }



    }
    return {};



}

std::vector<std::tuple<Coord, WayID, Distance> > Datastructures::route_shortest_distance(Coord /*fromxy*/, Coord /*toxy*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

Distance Datastructures::trim_ways()
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

Distance Datastructures::euclidean_distance_from_origin(const Coord &xy)
{
    return std::hypot(xy.x, xy.y);
}

Distance Datastructures::euclidean_distance_a_b(std::pair<Coord, Coord> coordPair)
{
    return std::hypot(coordPair.first.x - coordPair.second.x, coordPair.first.y - coordPair.second.y);
}

Distance Datastructures::way_distance(WayID way)
{
    const auto& waycoords = get_way_coords(way);

    auto endIt = waycoords.end();

    auto it = waycoords.begin();

    Distance distancexyxy = 0;

    while (std::next(it) != endIt) {
        distancexyxy = distancexyxy + std::hypot(it->x - std::next(it)->x, it->y - std::next(it)->y);
        ++it;
    }

    return distancexyxy;
}

bool Datastructures::smaller_coord(const Coord& a, const Coord& b, const Coord& comparePoint)
{
    Distance euclideanDistanceACP = euclidean_distance_a_b({a, comparePoint});
    Distance euclideanDistanceBCP = euclidean_distance_a_b({b, comparePoint});

    if (euclideanDistanceACP < euclideanDistanceBCP) { return true; }

    else if (euclideanDistanceBCP < euclideanDistanceACP) { return false; }

    else if (a.y < b.y) { return true;}

    return false;
}




