#define NB_MATH_IMPLEMENTATION
#define NB_PLATFORM_IMPLEMENTATION
#include "nb.h"

internal u64
thingamabobs_thingamajigs_and_screws(b32 part_one)
{
  Scratch scratch = scratch_start();
  String input_str = file_read_to_str_from_pathf(scratch.arena, "input/d1.txt");
  StringList input_id_list = str_splitf(scratch.arena, input_str, "\n");
  u64 id_count = input_id_list.node_count;
  u64 id_freq_count = 0;
  typedef struct FreqEntry FreqEntry;
  struct FreqEntry
  {
    u64 id;
    u64 count;
  };
  FreqEntry *id_freq_table = arena_push_array(scratch.arena, FreqEntry, id_count);
  for (StringNode *node = input_id_list.first;
       node;
       node = node->next)
  {
    String trimmed_str = str_trim(node->str);
    u64 id = str_parse_u64(&trimmed_str);
    b32 freq_entry_found = false;
    for (u64 i = 0; i < id_freq_count; i++)
    {
      if (id_freq_table[i].id == id)
      {
        id_freq_table[i].count++;
        freq_entry_found = true;
        break;
      }
    }
    if (!freq_entry_found)
    {
      FreqEntry *entry = id_freq_table + id_freq_count++;
      entry->id = id;
      entry->count = 1;
    }
  }
  u64 result = 1;
  for (u64 j = 0; j < 3; j++)
  {
    u64 target_id = 0;
    u64 target_index = 0;
    u64 target_count = part_one ? 0 : 0xffffffff;
    for (u64 i = 0; i < id_freq_count; i++)
    {
      b32 target_condition = part_one ? id_freq_table[i].count > target_count
                                      : id_freq_table[i].count < target_count;
      if (target_condition)
      {
        target_id = id_freq_table[i].id;
        target_index = i;
      }
      target_count = part_one ? max(target_count, id_freq_table[i].count)
                              : min(target_count, id_freq_table[i].count);
    }
    if (target_index+1 < id_freq_count)
    {
      id_freq_table[target_index] = id_freq_table[id_freq_count-1];
    }
    result *= target_id;
    id_freq_count--;
  }
  scratch_end(scratch);
  return result;
}

i32
main(void)
{
  scratch_allocate(GB(1));
  u64 part1_result = thingamabobs_thingamajigs_and_screws(true);
  u64 part2_result = thingamabobs_thingamajigs_and_screws(false);
  printf("part 1 result = %lu\n", part1_result);
  printf("part 2 result = %lu\n", part2_result);
  return 0;
}
