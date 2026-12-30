// lam_adapt_task @ 0c32e2  (126 bytes)

/* 20 ms LTFT adaptation wrapper (task 0x1F 0c4a30); calls 0c3dc6 and subtracts applied step
   [0xCE28+0x28] from PI integrator [0xCE28+0x46..0x4C] for bumpless handoff */

void lam_adapt_task(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  sVar2 = v_lam_bank_ptr;
  lam_adapt_core();
  uVar1 = v_lam_cl_flags;
  if ((uVar1 & 2) != 0) {
    uVar1 = v_lam_adapt_flags;
    if ((uVar1 & 1) == 0) {
      uVar1 = v_lam_adapt_flags;
      if ((uVar1 & 8) != 0) {
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 & 0xfffb;
      }
    }
    else {
      uVar1 = sVar2 + 0x28;
      uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x48U & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar2 + 0x48U & 0x3fff) + 0xf0000) = uVar4;
      uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x4aU & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar2 + 0x4aU & 0x3fff) + 0xf0000) = uVar4;
      uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x4cU & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar2 + 0x4cU & 0x3fff) + 0xf0000) = uVar4;
      uVar3 = v_lam_adapt_flags;
      if (((uVar3 & 8) == 0) && (uVar3 = v_lam_adapt_flags, (uVar3 & 4) == 0)) {
        uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x46U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(sVar2 + 0x46U & 0x3fff) + 0xf0000) = uVar4;
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 | 4;
      }
      else {
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 & 0xfffb;
      }
    }
    uVar4 = v_lam_adapt_flags;
    uVar1 = v_lam_adapt_flags;
    uVar3 = v_lam_adapt_flags;
    v_lam_adapt_flags = uVar3 & 0xfff7 | (uVar1 & 1) << 3;
  }
  return;
}


/* ---- disassembly ----
0c32e2  mov [-r0],r9
0c32e4  mov [-r0],r7
0c32e6  mov [-r0],r6
0c32e8  mov r9,0xd008
0c32ec  calls 0x0c3dc6
0c32f0  jnb 0xfdae.0x1,0x0c3358
0c32f4  jnb 0xfdb6.0x0,0x0c334e
0c32f8  mov r6,r9
0c32fa  add r6,#0x48
0c32fe  mov r12,[r6]
0c3300  mov r7,r9
0c3302  add r7,#0x28
0c3306  mov r13,[r7]
0c3308  calls 0x09904a
0c330c  mov [r6],r4
0c330e  mov r6,r9
0c3310  add r6,#0x4a
0c3314  mov r12,[r6]
0c3316  mov r13,[r7]
0c3318  calls 0x09904a
0c331c  mov [r6],r4
0c331e  mov r6,r9
0c3320  add r6,#0x4c
0c3324  mov r12,[r6]
0c3326  mov r13,[r7]
0c3328  calls 0x09904a
0c332c  mov [r6],r4
0c332e  jb 0xfdb6.0x3,0x0c334a
0c3332  jb 0xfdb6.0x2,0x0c334a
0c3336  mov r6,r9
0c3338  add r6,#0x46
0c333c  mov r12,[r6]
0c333e  mov r13,[r7]
0c3340  calls 0x09904a
0c3344  mov [r6],r4
0c3346  bset 0xfdb6.0x2
0c3348  jmpr cc_UC,0x0c3354
0c334a  LAB_0c334a: bclr 0xfdb6.0x2
0c334c  jmpr cc_UC,0x0c3354
0c334e  LAB_0c334e: jnb 0xfdb6.0x3,0x0c3354
0c3352  bclr 0xfdb6.0x2
0c3354  LAB_0c3354: bmov 0xfdb6.0x3,0xfdb6.0x0
0c3358  LAB_0c3358: mov r6,[r0+]
0c335a  mov r7,[r0+]
0c335c  mov r9,[r0+]
0c335e  rets
*/
