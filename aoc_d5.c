#define NB_MATH_IMPLEMENTATION
#define NB_PLATFORM_IMPLEMENTATION
#include "nb.h"

typedef enum OP
{
  OP_NULL,
  OP_APPEND,
  OP_MUL,
  OP_DIV,
  OP_REPLACE,
  OP_OCT,
  OP_BKSP,
} OP;

typedef struct OpCode OpCode;
struct OpCode
{
  OP code;
  u64 arg1;
  u64 arg2;
};

internal u64
op_code_evaluate(OpCode op, u64 reg)
{
  switch (op.code)
  {
    default: {}break;
    case OP_APPEND:
    {
      reg *= 10;
      reg += op.arg1;
    } break;
    case OP_MUL:
    {
      reg *= op.arg1;
    } break;
    case OP_BKSP:
    {
      reg /= 10;
    } break;
    case OP_DIV:
    {
      reg /= op.arg1;
    } break;
    case OP_REPLACE:
    {
      if (reg == 0 && op.arg1 == 0) // sneaky little case
      {
        reg = op.arg2;
      }
      else
      {
        u64 new = 0;
        u64 places = 0;
        while (reg)
        {
          new *= 10;
          u64 current = reg%10;
          new += op.arg2 * (current == op.arg1);
          new += current * (current != op.arg1);
          reg /= 10;
          places++;
        }
        // NOTE(nic): new is reversed, so unreverse it into reg lol
        while (places--)
        {
          reg *= 10;
          reg += new%10;
          new /= 10;
        }
      }
    } break;
    case OP_OCT:
    {
      u64 new = 0;
      for (i64 bit = 60; bit >= 0; bit -= 3)
      {
        new *= 10;
        new += (reg>>bit)&7;
      }
      reg = new;
    } break;
  }
  return reg;
}

internal u64
p1(OpCode *ops, u64 op_count)
{
  Scratch scratch = scratch_start();
  u64 op_count2 = op_count*op_count;
  u64 *results = arena_push_array_zero(scratch.arena, u64, op_count*op_count2*op_count2);
  u64 result_count = 0;
  // NOTE(nic): just do all the permutations for all number of buttons hehe
  for (u64 button_count = 1; button_count <= 3; button_count++)
  {
    OpCode instrs[3] = {0};
    // NOTE(nic): compute all permutations of 3 choose op_count (not actually? this probably has duplicates lol)
    for (u64 i = 0; i < op_count; i++)
    {
      instrs[0] = ops[i];
      for (u64 j = 0; j < op_count; j++)
      {
        instrs[1] = ops[j];
        for (u64 k = 0; k < op_count; k++)
        {
          instrs[2] = ops[k];
          u64 reg = 0;
          for (u64 instr_index = 0; instr_index < button_count; instr_index++)
          {
            reg = op_code_evaluate(instrs[instr_index], reg);
          }
          // NOTE(nic): make sure reg is unique before appending to the results
          b32 new_result = true;
          for (u64 result_index = 0; result_index < result_count; result_index++)
          {
            if (results[result_index] == reg)
            {
              new_result = false;
              break;
            }
          }
          if (new_result)
          {
            results[result_count++] = reg;
          }
        }
      }
    }
  }
  // NOTE(nic): sum the unique results
  u64 result = 0;
  for (u64 i = 0; i < result_count; i++)
  {
    result += results[i];
  }
  scratch_end(scratch);
  return result;
}

internal u64
p2(OpCode *ops, u64 op_count)
{
  Scratch scratch = scratch_start();
  u64 options_to_consider = 10000;
  b32 *reachable = arena_push_array_zero(scratch.arena, b32, options_to_consider);
  reachable[0] = true;
  u64 stack_count = 1;
  u64 *stack = arena_push_array_zero(scratch.arena, u64, options_to_consider);
  // NOTE(nic): dfs all possilbe op code inputs producing valid numbers
  u64 result = 0;
  while (stack_count)
  {
    u64 current = stack[--stack_count];
    for (u64 i = 0; i < op_count; i++)
    {
      u64 reg = op_code_evaluate(ops[i], current);
      if (reg <= 9999 && !reachable[reg])
      {
        reachable[reg] = true;
        stack[stack_count++] = reg;
        result += reg;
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
  String input_str = file_read_to_str_from_pathf(scratch.arena, "input/d5.txt");
  input_str = str_trim(input_str);
  // NOTE(nic): parse input, gather all available ops
  StringList input_list = str_splitf(scratch.arena, input_str, " ");
  OpCode *ops = arena_push_array_zero(scratch.arena, OpCode, input_str.size);
  u64 op_count = 0;
  for (StringNode *node = input_list.first;
       node;
       node = node->next)
  {
    String op_str = str_trim(node->str);
    op_str = str_pop_front(op_str, 1);
    op_str = str_pop_back(op_str, 1);
    String op_str_parsed = op_str;
    OpCode op = {0};
    switch (op_str.str[0])
    {
      case '*': op.code = OP_MUL; break;
      case '/': op.code = OP_DIV; break;
      case 'o': op.code = OP_OCT; break;
      case 'b': op.code = OP_BKSP; break;
    }
    if (str_find(op_str, str_lit("->"), 0, 0) < op_str.size)
    {
      u64 replacee = str_parse_u64(&op_str_parsed);
      op_str_parsed = str_pop_front(op_str_parsed, 2);
      u64 replacer = str_parse_u64(&op_str_parsed);
      op.code = OP_REPLACE;
      op.arg1 = replacee;
      op.arg2 = replacer;
    }
    op.code += op.code == OP_NULL; // OP_APPEND
    if (op.code == OP_APPEND || op.code == OP_MUL || op.code == OP_DIV)
    {
      if (op.code != OP_APPEND)
      {
        op_str_parsed = str_pop_front(op_str_parsed, 1);
      }
      op.arg1 = str_parse_u64(&op_str_parsed);
    }
    ops[op_count++] = op;
  }
  // NOTE(nic): compute results
  u64 p1_result = p1(ops, op_count);
  u64 p2_result = p2(ops, op_count);
  printf("part 1 result = %lu\n", p1_result);
  printf("part 2 result = %lu\n", p2_result);
  return 0;
}
