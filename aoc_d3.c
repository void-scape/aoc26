#define NB_MATH_IMPLEMENTATION
#define NB_PLATFORM_IMPLEMENTATION
#include "nb.h"

internal u64
count_trees_i_guess(String input_str, b32 do_swizzle)
{
  u64 result = 0;
  u64 grid_height = 0;
  u64 grid_width = 0;
  Scratch scratch = scratch_start();
  b32 *grid = arena_push_array(scratch.arena, b32, input_str.size);
  StringList input_id_list = str_splitf(scratch.arena, input_str, "\n");
  for (StringNode *node = input_id_list.first;
       node;
       node = node->next)
  {
    String row_str = str_trim(node->str);
    if (row_str.size)
    {
      assert(grid_width == 0 || grid_width == row_str.size);
      grid_width = row_str.size;
      for (u64 x = 0; x < row_str.size; x++)
      {
        grid[grid_height * grid_width+x] = row_str.str[x] == '#';
      }
      grid_height++;
    }
  }
  for (u64 size = 2; size <= min(grid_width, grid_height); size++)
  {
    for (u64 y = 0; y <= grid_height-size; y++)
    {
      for (u64 x = 0; x <= grid_width-size; x++)
      {
        result += grid[y*grid_width+x]
                  && grid[y*grid_width+(x+size-1)]
                  && grid[(y+size-1)*grid_width+x]
                  && grid[(y+size-1)*grid_width+(x+size-1)];

        if (do_swizzle)
        {
          for (u64 swizzle = 1; swizzle < size-1; swizzle++)
          {
            result += grid[y*grid_width+x+swizzle]
                      && grid[(y+swizzle)*grid_width+(x+size-1)]
                      && grid[(y+size-1-swizzle)*grid_width+x]
                      && grid[(y+size-1)*grid_width+(x+size-1)-swizzle];
          }
        }
      }
    }
  }
  return result;
}

i32
main(void)
{
  scratch_allocate(GB(1));
  Scratch scratch = scratch_start();
  String input_str = file_read_to_str_from_pathf(scratch.arena, "input/d3.txt");
  input_str = str_trim(input_str);
  u64 p1_result = count_trees_i_guess(input_str, false);
  u64 p2_result = count_trees_i_guess(input_str, true);
  printf("part 1 result = %lu\n", p1_result);
  printf("part 2 result = %lu\n", p2_result);
  return 0;
}
