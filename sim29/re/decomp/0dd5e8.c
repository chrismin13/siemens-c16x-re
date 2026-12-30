// fuel_tc_async_filter @ 0dd5e8  (56 bytes)

/* called by 0dc790: recursive filter 0xD490 = 0xD490*0xF1BEB + 0xD494*0xF1BEA -> tip-in async
   enrichment term 0xD482 = -0xD490 when 0xFD8C.11 */

void fuel_tc_async_filter(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  
  uVar3 = DAT_00d494;
  uVar2 = lib_mul_s16_u8_shr8(uVar3,DAT_0f1bea);
  uVar3 = DAT_00d490;
  uVar3 = lib_mul_s16_u8_shr8(uVar3,DAT_0f1beb);
  sVar4 = lib_add_sat_s16(uVar3,uVar2);
  DAT_00d490 = sVar4;
  uVar1 = v_vss_tc_flags;
  if ((uVar1 & 0x800) == 0) {
    v_fuel_tc_async = 0;
    return;
  }
  v_fuel_tc_async = -sVar4;
  return;
}


/* ---- disassembly ----
0dd5e8  mov r12,0xd494
0dd5ec  movbz r13,0x1bea
0dd5f0  calls 0x098e22
0dd5f4  mov [-r0],r4
0dd5f6  mov r12,0xd490
0dd5fa  movbz r13,0x1beb
0dd5fe  calls 0x098e22
0dd602  mov r12,r4
0dd604  mov r13,[r0+]
0dd606  calls 0x0984b2
0dd60a  mov 0xd490,r4
0dd60e  jnb 0xfd8c.0xb,0x0dd61a
0dd612  neg r4
0dd614  mov 0xd482,r4
0dd618  ret
0dd61a  LAB_0dd61a: mov 0xd482,0xff1c
0dd61e  ret
*/
