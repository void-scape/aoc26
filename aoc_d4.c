#define NB_MATH_IMPLEMENTATION
#define NB_PLATFORM_IMPLEMENTATION
#include "nb.h"

// NOTE(nic): yeah, so it turns out this brute forcing way is really annoying
// and way more work than i thought it would be ffs. i got the idea in my head
// and wanted to see how it looked
internal u64
p1_stupid_fucking_slow(String input_str)
{
  Scratch scratch = scratch_start();
  u8 *permutations[8] = {arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1)),
                         arena_push_bytes(scratch.arena, GB(1))};
  u64 permutation_count[8];
  for (u64 i = 0; i < 8; i++)
  {
    // NOTE(nic): generate ALL POSSIBLE sequences, god save my soul
    u64 code_size = i + 1;
    u8 *permutation_ptr = permutations[i];
    if (code_size >= 1)
      for (u64 i0 = 0; i0 <= 9; i0++)
    {
      if (code_size >= 2)
        for (u64 i1 = 0; i1 <= 9; i1++)
      {
        if (code_size >= 3)
          for (u64 i2 = 0; i2 <= 9; i2++)
        {
          if (code_size >= 4)
            for (u64 i3 = 0; i3 <= 9; i3++)
          {
            if (code_size >= 5)
              for (u64 i4 = 0; i4 <= 9; i4++)
            {
              if (code_size >= 6)
                for (u64 i5 = 0; i5 <= 9; i5++)
              {
                if (code_size >= 7)
                  for (u64 i6 = 0; i6 <= 9; i6++)
                {
                  if (code_size >= 8)
                    for (u64 i7 = 0; i7 <= 9; i7++)
                  {
                    if (code_size == 8)
                    {
                      permutation_ptr[0] = i0;
                      permutation_ptr[1] = i1;
                      permutation_ptr[2] = i2;
                      permutation_ptr[3] = i3;
                      permutation_ptr[4] = i4;
                      permutation_ptr[5] = i5;
                      permutation_ptr[6] = i6;
                      permutation_ptr[7] = i7;
                      permutation_ptr += 8;
                    }
                  }
                  if (code_size == 7)
                  {
                    permutation_ptr[0] = i0;
                    permutation_ptr[1] = i1;
                    permutation_ptr[2] = i2;
                    permutation_ptr[3] = i3;
                    permutation_ptr[4] = i4;
                    permutation_ptr[5] = i5;
                    permutation_ptr[6] = i6;
                    permutation_ptr += 7;
                  }
                }
                if (code_size == 6)
                {
                  permutation_ptr[0] = i0;
                  permutation_ptr[1] = i1;
                  permutation_ptr[2] = i2;
                  permutation_ptr[3] = i3;
                  permutation_ptr[4] = i4;
                  permutation_ptr[5] = i5;
                  permutation_ptr += 6;
                }
              }
              if (code_size == 5)
              {
                permutation_ptr[0] = i0;
                permutation_ptr[1] = i1;
                permutation_ptr[2] = i2;
                permutation_ptr[3] = i3;
                permutation_ptr[4] = i4;
                permutation_ptr += 5;
              }
            }
            if (code_size == 4)
            {
              permutation_ptr[0] = i0;
              permutation_ptr[1] = i1;
              permutation_ptr[2] = i2;
              permutation_ptr[3] = i3;
              permutation_ptr += 4;
            }
          }
          if (code_size == 3)
          {
            permutation_ptr[0] = i0;
            permutation_ptr[1] = i1;
            permutation_ptr[2] = i2;
            permutation_ptr += 3;
          }
        }
        if (code_size == 2)
        {
          permutation_ptr[0] = i0;
          permutation_ptr[1] = i1;
          permutation_ptr += 2;
        }
      }
      if (code_size == 1)
      {
        permutation_ptr[0] = i0;
        permutation_ptr += 1;
      }
    }
    permutation_count[i] = (permutation_ptr-permutations[i])/code_size;
  }

  u64 result = 0;
  StringList input_id_list = str_splitf(scratch.arena, input_str, "\n");
  for (StringNode *node = input_id_list.first;
       node;
       node = node->next)
  {
    // NOTE(nic): normalize characters
    String code_str = str_trim(node->str);
    u64 code_size = code_str.size;
    assert(code_size <= 8);
    u64 code[node->str.size];
    u64 slots_to_permute_count = 0;
    u64 slots_to_permute[code_size];
    for (u64 i = 0; i < code_size; i++)
    {
      switch (code_str.str[i])
      {
        default: {}break;
        case 'r': code[i] = 0; break;
        case 'o': code[i] = 1; break;
        case 'y': code[i] = 2; break;
        case 'g': code[i] = 3; break;
        case 'b': code[i] = 4; break;
        case 'v': code[i] = 5; break;
        case '?':
        {
          slots_to_permute[slots_to_permute_count++] = i;
        } break;
      }
    }
    u64 shortest_sequence = code_size;
    if (slots_to_permute_count == code_size-1)
    {
      shortest_sequence = 1;
    }
    else if (slots_to_permute_count)
    {
      for (u64 permute_index = 0;
           permute_index < permutation_count[slots_to_permute_count-1];
           permute_index++)
      {
        // NOTE(nic): fill in ? with the permutation
        for (u64 i = 0; i < slots_to_permute_count; i++)
        {
          u64 slot = slots_to_permute[i];
          code[slot] = permutations[slots_to_permute_count-1][permute_index*slots_to_permute_count+i];
        }
        // NOTE(nic): find smallest possible substring
        for (i64 i = 1; i < code_size; i++)
        {
          for (i64 j = 1; j < code_size; j++)
          {
            u64 bytes = max(min(i, (i64)code_size-i*j), 0);
            if (mem_compare_array(code, code+j*i, bytes) != 0)
            {
              goto mismatch1;
            }
          }
          shortest_sequence = min(shortest_sequence, i);
          break;
          mismatch1:;
        }
        if (shortest_sequence == 1)
        {
          break;
        }
      }
    }
    else
    {
      // NOTE(nic): find smallest possible substring
      for (i64 i = 1; i < code_size; i++)
      {
        for (i64 j = 1; j < code_size; j++)
        {
          u64 bytes = max(min(i, (i64)code_size-i*j), 0);
          if (mem_compare_array(code, code+j*i, bytes) != 0)
          {
            goto mismatch2;
          }
        }
        shortest_sequence = min(shortest_sequence, i);
        break;
        mismatch2:;
      }
    }
    printf("%.*s -> %lu\n", str_varg(code_str), shortest_sequence);
    result += shortest_sequence;
  }
  return result;
}

internal u64
p1(String input_str)
{
  u64 result = 0;
  Scratch scratch = scratch_start();
  StringList input_id_list = str_splitf(scratch.arena, input_str, "\n");
  for (StringNode *node = input_id_list.first;
       node;
       node = node->next)
  {
    String sequence_str = str_trim(node->str);
    u64 sequence_size = sequence_str.size;
    u8 *sequence = sequence_str.str;
    u64 shortest_sequence = sequence_size;
    // NOTE(nic): find smallest possible substring
    b32 bound[sequence_size];
    u8 bindings[sequence_size];
    for (i64 i = 1; i < sequence_size; i++)
    {
      b32 valid_sequence = true;
      mem_zero_array(bound, sequence_size);
      for (i64 j = 1; j < sequence_size; j++)
      {
        u64 bytes = max(min(i, (i64)sequence_size-i*j), 0);
        for (u64 k = 0; k < bytes; k++)
        {
          // NOTE(nic): record the bindings
          if (sequence[k] == '?' && !bound[k] && sequence[i*j+k] != '?')
          {
            bindings[k] = sequence[i*j+k];
            bound[k] = true;
          }
          // NOTE(nic): match the character
          if (sequence[k] != sequence[i*j+k] &&
              ((sequence[k] != '?' && sequence[i*j+k] != '?')
               || (sequence[k] == '?' && bindings[k] != sequence[i*j+k])))
          {
            valid_sequence = false;
            break;
          }
        }
      }
      if (valid_sequence)
      {
        shortest_sequence = i;
        break;
      }
    }
    result += shortest_sequence;
  }
  return result;
}

internal u64
p2(String input_str)
{
  // NOTE(nic): literally just remove white space lol
  u8 *start = input_str.str;
  u8 *end = start;
  for (u64 i = 0; i < input_str.size; i++)
  {
    while (ascii_is_whitespace(*end)) end++;
    *start++ = *end++;
  }
  input_str.size -= end - start;
  return p1(input_str);
}

i32
main(void)
{
  scratch_allocate(GB(69));
  Scratch scratch = scratch_start();
  String input_str = file_read_to_str_from_pathf(scratch.arena, "input/d4.txt");
  input_str = str_trim(input_str);
  u64 p1_result = p1(input_str);
  u64 p2_result = p2(input_str);
  printf("part 1 result = %lu\n", p1_result);
  printf("part 2 result = %lu\n", p2_result);
  return 0;
}
