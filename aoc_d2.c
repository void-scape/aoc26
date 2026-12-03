#define NB_MATH_IMPLEMENTATION
#define NB_PLATFORM_IMPLEMENTATION
#include "nb.h"

internal u64
p1(String input_str)
{
  u64 result = 0;
  u64 last_char = 'r';
  u64 chars[] = {'r', 'o', 'y', 'g', 'b', 'v'};
  u64 next_char_index = 1;
  for (u64 i = 0; i < input_str.size; i++)
  {
    u64 target_char = input_str.str[i];
    b32 already_equal = last_char == target_char;
    while (already_equal || last_char != target_char)
    {
      already_equal = false;
      last_char = chars[++next_char_index%array_len(chars)];
      result++;
    }
  }
  result++;
  return result;
}

internal u64
p2(String input_str)
{
  u64 char_counts[6] = {0};
  u64 chars[] = {'r', 'o', 'y', 'g', 'b', 'v'};
  for (u64 i = 0; i < input_str.size; i++)
  {
    switch (input_str.str[i])
    {
      case 'r': char_counts[0]++; break;
      case 'o': char_counts[1]++; break;
      case 'y': char_counts[2]++; break;
      case 'g': char_counts[3]++; break;
      case 'b': char_counts[4]++; break;
      case 'v': char_counts[5]++; break;
    }
  }
  u64 str_index = 0;
  for (u64 i = 0; i < char_counts[0]; i++)
  {
    input_str.str[str_index++] = 'r';
  }
  for (u64 i = 5; i > 0; i--)
  {
    for (u64 j = 0; j < char_counts[i]; j++)
    {
      input_str.str[str_index++] = chars[i];
    }
  }
  return p1(input_str);
}

i32
main(void)
{
  scratch_allocate(GB(1));
  Scratch scratch = scratch_start();
  String input_str = file_read_to_str_from_pathf(scratch.arena, "input/d2.txt");
  input_str = str_trim(input_str);
  u64 p1_result = p1(input_str);
  u64 p2_result = p2(input_str);
  printf("part 1 result = %lu\n", p1_result);
  printf("part 2 result = %lu\n", p2_result);
  return 0;
}
