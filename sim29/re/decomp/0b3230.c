// ign_knk_retard_lim @ 0b3230  (142 bytes)

/* 10 ms (0b30dc): when monitor active (0xFD5A.8) or 0xF226B != 0, compute 0xE15B = 0xE174 - 0xE171
   - min(0xE1FA..FD), 0xE15A = max(0xE15B, 0xE16D) */

void ign_knk_retard_lim(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  short sVar7;
  char cVar8;
  byte bVar9;
  
  uVar4 = v_mon_state_flags;
  if (((uVar4 & 0x100) == 0) && (DAT_0f226b == '\0')) {
    v_ign_knk_ret_ceil = 0xff;
  }
  else {
    cVar8 = '\x7f';
    bVar9 = 0;
    do {
      if (*(char *)(bVar9 + 0xe1fa) <= cVar8) {
        cVar8 = *(char *)((uint3)(bVar9 + 0xe1fa & 0x3fff) + 0xf0000);
      }
      bVar9 = bVar9 + 1;
    } while (bVar9 < 4);
    uVar3 = v_ign_opt_sum;
    uVar5 = v_ign_base_sum;
    uVar6 = lib_sub_u16_sat_s16(uVar3,uVar5);
    sVar7 = lib_sub_sat_s16(uVar6,(short)cVar8);
    if (sVar7 < 0x100) {
      if (sVar7 < 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = (undefined1)sVar7;
      }
    }
    else {
      uVar5 = 0xff;
    }
    DAT_00e15b = uVar5;
    bVar2 = v_ign_exh_ret_lim;
    bVar9 = DAT_00e15b;
    bVar1 = DAT_00e15b;
    if (bVar2 == bVar1 || bVar2 < bVar9) {
      uVar5 = DAT_00e15b;
    }
    else {
      uVar5 = v_ign_exh_ret_lim;
    }
    v_ign_knk_ret_ceil = uVar5;
  }
  return;
}


/* ---- disassembly ----
0b3230  mov [-r0],r9
0b3232  mov [-r0],r7
0b3234  mov [-r0],r6
0b3236  jb 0xfd5a.0x8,0x0b3242
0b323a  movb RL4,0x226b
0b323e  cmpb RL4,#0x0
0b3240  jmpr cc_EQ,0x0b32b2
0b3242  LAB_0b3242: movb RL6,#0x7f
0b3246  movb RL7,#0x0
0b3248  LAB_0b3248: mov r1,#0xe1fa
0b324c  movbz r4,RL7
0b324e  add r1,r4
0b3250  cmpb RL6,[r1]
0b3252  jmpr cc_SGE,0x0b3258
0b3254  jmpr cc_UC,0x0b3256
0b3256  LAB_0b3256: jmpr cc_UC,0x0b325a
0b3258  LAB_0b3258: movb RL6,[r1]
0b325a  LAB_0b325a: addb RL7,#0x1
0b325c  cmpb RL7,#0x4
0b325e  jmpr cc_C,0x0b3248
0b3260  movbz r12,0xe174
0b3264  movbz r13,0xe171
0b3268  calls 0x098ffa
0b326c  mov r9,r4
0b326e  mov r12,r9
0b3270  movbs r13,RL6
0b3272  calls 0x09904a
0b3276  mov r9,r4
0b3278  cmp r9,#0xff
0b327c  jmpr cc_SLE,0x0b3286
0b327e  jmpr cc_UC,0x0b3280
0b3280  LAB_0b3280: mov r4,#0xff
0b3284  jmpr cc_UC,0x0b3292
0b3286  LAB_0b3286: cmp r9,#0x0
0b3288  jmpr cc_SGE,0x0b3290
0b328a  jmpr cc_UC,0x0b328c
0b328c  LAB_0b328c: mov r4,#0x0
0b328e  jmpr cc_UC,0x0b3292
0b3290  LAB_0b3290: mov r4,r9
0b3292  LAB_0b3292: movb 0xe15b,RL4
0b3296  movb RL5,0xe16d
0b329a  cmpb RL5,0xe15b
0b329e  jmpr cc_ULE,0x0b32a8
0b32a0  jmpr cc_UC,0x0b32a2
0b32a2  LAB_0b32a2: movb RL4,0xe16d
0b32a6  jmpr cc_UC,0x0b32ac
0b32a8  LAB_0b32a8: movb RL4,0xe15b
0b32ac  LAB_0b32ac: movb 0xe15a,RL4
0b32b0  jmpr cc_UC,0x0b32b6
0b32b2  LAB_0b32b2: movb 0xe15a,0xff1e
0b32b6  LAB_0b32b6: mov r6,[r0+]
0b32b8  mov r7,[r0+]
0b32ba  mov r9,[r0+]
0b32bc  rets
*/
