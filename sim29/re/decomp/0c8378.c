// air_adapt_powerdown_save @ 0c8378  (102 bytes)

/* Power-down (0d1460): blends additive (0xC33A), long-term idle (0xC33C), and multiplicative
   (0xC33E) throttle-area trims with previous key-cycle snapshots 0xD084..0xD088 */

void air_adapt_powerdown_save(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar4 = v_air_flags;
  if ((uVar4 & 2) != 0) {
    uVar5 = v_air_area_add_nvm;
    uVar2 = DAT_00d084;
    uVar5 = lib_absdiff_s16(uVar5,uVar2);
    DAT_00d09c = uVar5;
    uVar4 = v_air_flags;
    if ((uVar4 & 0x1000) != 0) {
      uVar2 = v_air_area_add_lt_nvm;
      uVar5 = v_air_area_add_nvm;
      uVar5 = lib_lerp_s16(uVar2,uVar5,(ushort)DAT_0f18c7 << 8);
      v_air_area_add_lt_nvm = uVar5;
    }
  }
  sVar1 = v_air_area_add_nvm;
  sVar3 = DAT_00d084;
  v_air_area_add_nvm = (sVar1 >> 1) + (sVar3 >> 1);
  sVar1 = v_air_area_mult_nvm;
  sVar3 = DAT_00d086;
  v_air_area_mult_nvm = (sVar1 >> 1) + (sVar3 >> 1);
  sVar1 = v_air_area_add_lt_nvm;
  sVar3 = DAT_00d088;
  v_air_area_add_lt_nvm = (sVar1 >> 1) + (sVar3 >> 1);
  return;
}


/* ---- disassembly ----
0c8378  jnb 0xfd4e.0x1,0x0c83a6
0c837c  mov r12,0xc33a
0c8380  mov r13,0xd084
0c8384  calls 0x09905a
0c8388  mov 0xd09c,r4
0c838c  jnb 0xfd4e.0xc,0x0c83a6
0c8390  mov r12,0xc33c
0c8394  mov r13,0xc33a
0c8398  movbz r14,0x18c7
0c839c  shl r14,#0x8
0c839e  calls 0x0985e2
0c83a2  mov 0xc33c,r4
0c83a6  LAB_0c83a6: mov r4,0xc33a
0c83aa  ashr r4,#0x1
0c83ac  mov r5,0xd084
0c83b0  ashr r5,#0x1
0c83b2  add r4,r5
0c83b4  mov 0xc33a,r4
0c83b8  mov r5,0xc33e
0c83bc  ashr r5,#0x1
0c83be  mov r2,0xd086
0c83c2  ashr r2,#0x1
0c83c4  add r5,r2
0c83c6  mov 0xc33e,r5
0c83ca  mov r2,0xc33c
0c83ce  ashr r2,#0x1
0c83d0  mov r3,0xd088
0c83d4  ashr r3,#0x1
0c83d6  add r2,r3
0c83d8  mov 0xc33c,r2
0c83dc  rets
*/
