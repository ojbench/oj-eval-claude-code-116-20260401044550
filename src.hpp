#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>
#include <utility>
#include <deque>

struct Map;
enum class instruction{UP, DOWN, LEFT, RIGHT, NONE};

bool is_food(Map* map, int x, int y);
bool is_wall(Map* map, int x, int y);
void eat_food(Map* map, int x, int y);
int get_height(Map* map);
int get_width(Map* map);

struct Snake{
  std::deque<std::pair<int, int>> body;
  instruction current_direction;

  void initialize(int x, int y, instruction ins){
    body.clear();
    body.push_back({x, y});
    current_direction = ins;
  }

  int get_length(){
    return body.size();
  }

  bool move(Map* map, instruction ins){
    // Determine next direction
    instruction next_direction = (ins == instruction::NONE) ? current_direction : ins;

    // Check for reverse direction - this is death
    if ((current_direction == instruction::UP && next_direction == instruction::DOWN) ||
        (current_direction == instruction::DOWN && next_direction == instruction::UP) ||
        (current_direction == instruction::LEFT && next_direction == instruction::RIGHT) ||
        (current_direction == instruction::RIGHT && next_direction == instruction::LEFT)) {
      return false;
    }

    current_direction = next_direction;

    // Calculate new head position
    int head_x = body.front().first;
    int head_y = body.front().second;

    switch (current_direction) {
      case instruction::UP:
        head_x--;
        break;
      case instruction::DOWN:
        head_x++;
        break;
      case instruction::LEFT:
        head_y--;
        break;
      case instruction::RIGHT:
        head_y++;
        break;
      default:
        break;
    }

    // Check boundaries
    if (head_x < 0 || head_x >= get_height(map) || head_y < 0 || head_y >= get_width(map)) {
      return false;
    }

    // Check wall collision
    if (is_wall(map, head_x, head_y)) {
      return false;
    }

    // Check if ate food
    bool ate_food = is_food(map, head_x, head_y);

    // Check self collision
    // If not eating food, the tail will be removed, so we can ignore collision with tail
    for (size_t i = 0; i < body.size(); i++) {
      if (body[i].first == head_x && body[i].second == head_y) {
        // If moving to tail position and not eating food, it's OK (tail will move)
        if (!ate_food && i == body.size() - 1) {
          continue;
        }
        return false;
      }
    }

    // Add new head
    body.push_front({head_x, head_y});

    if (ate_food) {
      eat_food(map, head_x, head_y);
      // Don't remove tail - snake grows
    } else {
      // Remove tail - normal move
      body.pop_back();
    }

    return true;
  }

  std::pair<int, std::pair<int,int>*> get_snake(){
    int length = body.size();
    std::pair<int, int>* snake_arr = new std::pair<int, int>[length];
    for (int i = 0; i < length; i++) {
      snake_arr[i] = body[i];
    }
    return {length, snake_arr};
  }
};

const int MaxWidth = 20;
struct Map{
  bool wall[MaxWidth][MaxWidth];
  bool food[MaxWidth][MaxWidth];
  int width, height;

  int get_height(){
    return height;
  }

  int get_width(){
    return width;
  }

  bool is_food(int x, int y){
    return food[x][y];
  }

  void eat_food(int x, int y){
    food[x][y] = false;
  }

  bool is_wall(int x, int y){
    return wall[x][y];
  }

  void initialize(Snake *snake){
    char str[MaxWidth];
    int head_x = -1, head_y = -1;
    instruction ins;

    // Read map dimensions
    std::cin >> height >> width;

    // Initialize arrays
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        wall[i][j] = false;
        food[i][j] = false;
      }
    }

    // Read map
    for (int i = 0; i < height; i++) {
      std::cin >> str;
      for (int j = 0; j < width; j++) {
        if (str[j] == '#') {
          wall[i][j] = true;
        } else if (str[j] == '*') {
          food[i][j] = true;
        } else if (str[j] == '@') {
          head_x = i;
          head_y = j;
        }
      }
    }

    // Read initial direction
    std::cin >> str;
    switch(str[0]){
      case 'U':
        ins = instruction::UP;
        break;
      case 'D':
        ins = instruction::DOWN;
        break;
      case 'L':
        ins = instruction::LEFT;
        break;
      case 'R':
        ins = instruction::RIGHT;
        break;
      default:
        ins = instruction::NONE;
    }

    snake->initialize(head_x, head_y, ins);
  }

  void print(Snake *snake){
    auto snake_body = snake->get_snake();
    int length = snake_body.first;
    std::pair<int, int>* positions = snake_body.second;

    // Create a grid for display
    char grid[MaxWidth][MaxWidth];
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        if (wall[i][j]) {
          grid[i][j] = '#';
        } else if (food[i][j]) {
          grid[i][j] = '*';
        } else {
          grid[i][j] = '.';
        }
      }
    }

    // Place snake body
    for (int i = 0; i < length; i++) {
      int x = positions[i].first;
      int y = positions[i].second;
      if (i == 0) {
        grid[x][y] = '@';  // Head
      } else {
        grid[x][y] = 'o';  // Body
      }
    }

    // Print the grid
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        std::cout << grid[i][j];
      }
      std::cout << std::endl;
    }

    delete[] positions;
  }
};

struct Game{
  Map *map;
  Snake *snake;
  int score;
  int round;

  void initialize(){
    map = new Map();
    snake = new Snake();
    map->initialize(snake);
    score = 0;
    round = 0;
  }

  bool step(){
    char str[MaxWidth];
    std::cin >> str;
    instruction ins;
    switch(str[0]){
      case 'U':
        ins = instruction::UP;
        break;
      case 'D':
        ins = instruction::DOWN;
        break;
      case 'L':
        ins = instruction::LEFT;
        break;
      case 'R':
        ins = instruction::RIGHT;
        break;
      default:
        ins = instruction::NONE;
    }
    if(snake->move(map, ins)){
      score++;
    }else{
      return false;
    }
    return true;
  }

  void print(){
    std::cout<< "Round: " << round << std::endl;
    map->print(snake);
  }

  void play(){
    while(step()){
      round++;
      print();
    }
    score += snake->get_length();
    std::cout << "Game Over" << std::endl;
    std::cout << "Score: " << score << std::endl;
  }
};
#endif
