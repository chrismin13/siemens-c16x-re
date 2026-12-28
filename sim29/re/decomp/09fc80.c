// FUN_09fc80 @ 09fc80  (58 bytes)

undefined2 FUN_09fc80(undefined2 param_1)

{
  byte bVar1;
  undefined2 uVar2;
  
  bVar1 = (char)param_1 + 0x70;
  if (0xd < bVar1) {
    return 2;
  }
                    /* WARNING: Could not emulate address calculation at 0x09fca8 */
                    /* WARNING: Treating indirect jump as call */
  uVar2 = (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x52a8 & 0x3fff) | 0x90000))(param_1);
  return uVar2;
}


/* ---- disassembly ----
09fc80  mov [-r0],r12
09fc82  mov [-r0],r9
09fc84  mov [-r0],r8
09fc86  mov [-r0],r7
09fc88  mov [-r0],r6
09fc8a  mov r7,r13
09fc8c  mov r8,r15
09fc8e  mov r9,r14
09fc90  movb RL6,#0x2
09fc92  mov r4,r12
09fc94  subb RL4,#0x90
09fc98  cmpb RL4,#0xd
09fc9c  jmpa cc_UGT,0x09fe1e
09fca0  movbz r4,RL4
09fca2  shl r4,#0x1
09fca4  add r4,#0x52a8
09fca8  mov r4,[r4]
09fcaa  jmpi cc_UC,[r4]
09fe1e  LAB_09fe1e: movb RL4,RL6
09fe20  mov r6,[r0+]
09fe22  mov r7,[r0+]
09fe24  mov r8,[r0+]
09fe26  mov r9,[r0+]
09fe28  add r0,#0x2
09fe2a  rets
*/
