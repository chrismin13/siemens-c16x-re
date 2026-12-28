// sys_ols_diag_write @ 0cb752  (232 bytes)

/* referenced by 0b8342: deserializes diagnostic write payload into Oil Life System RAM (inverse of
   0cb83a) */

void sys_ols_diag_write(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00e42c = CONCAT11(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000),
                        *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000));
  v_ols_rem_days =
       CONCAT11(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000));
  if (*(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) == -0x56) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x80;
  }
  else {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xff7f;
  }
  DAT_00e69b = *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000);
  DAT_00e69a = *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000);
  DAT_00e699 = *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000);
  DAT_00e698 = *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  DAT_00e69f = *(undefined1 *)((uint3)(param_1 + 9 & 0x3fff) + 0x70000);
  DAT_00e69e = *(undefined1 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000);
  DAT_00e69d = *(undefined1 *)((uint3)(param_1 + 0xb & 0x3fff) + 0x70000);
  DAT_00e69c = *(undefined1 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000);
  v_ols_rem_fuel2 =
       CONCAT11(*(undefined1 *)((uint3)(param_1 + 0xd & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x70000));
  v_ols_cmd = *(undefined1 *)((uint3)(param_1 + 0xf & 0x3fff) + 0x70000);
  uVar3 = 0;
  uVar1 = param_1 + 0x10;
  do {
    uVar2 = uVar1;
    (&v_ols_hist_bytes)[uVar3] = *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000);
    uVar3 = uVar3 + 1;
    uVar1 = uVar2 + 1;
  } while (uVar3 < 6);
  v_ols_rem_fuel1 =
       CONCAT11(*(undefined1 *)((uint3)(uVar2 + 1 & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(uVar2 + 2 & 0x3fff) + 0x70000));
  DAT_00e420 = CONCAT11(*(undefined1 *)((uint3)(uVar2 + 3 & 0x3fff) + 0x70000),
                        *(undefined1 *)((uint3)(uVar2 + 4 & 0x3fff) + 0x70000));
  v_ols_rem_dist =
       CONCAT11(*(undefined1 *)((uint3)(uVar2 + 5 & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(uVar2 + 6 & 0x3fff) + 0x70000));
  uVar3 = 0;
  uVar1 = uVar2 + 7;
  do {
    uVar2 = uVar1;
    (&v_ols_diag_pcts)[uVar3] = *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000);
    uVar3 = uVar3 + 1;
    uVar1 = uVar2 + 1;
  } while (uVar3 < 8);
  v_ols_limit_mask = *(undefined1 *)((uint3)(uVar2 + 1 & 0x3fff) + 0x70000);
  if (*(char *)((uint3)(uVar2 + 2 & 0x3fff) + 0x70000) == -0x56) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x100;
  }
  else {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfeff;
  }
  DAT_00e434 = CONCAT11(*(undefined1 *)((uint3)(uVar2 + 3 & 0x3fff) + 0x70000),
                        *(undefined1 *)((uint3)(uVar2 + 4 & 0x3fff) + 0x70000));
  return;
}


/* ---- disassembly ----
0cb752  movb RL1,[r12+]
0cb754  movb RL2,[r12+]
0cb756  movbz r13,RL2
0cb758  movbz r14,RL1
0cb75a  shl r14,#0x8
0cb75c  or r13,r14
0cb75e  mov 0xe42c,r13
0cb762  movb RL1,[r12+]
0cb764  movb RL2,[r12+]
0cb766  movbz r14,RL2
0cb768  movbz r15,RL1
0cb76a  shl r15,#0x8
0cb76c  or r14,r15
0cb76e  mov 0xe42e,r14
0cb772  movb RL1,[r12+]
0cb774  cmpb RL1,#0xaa
0cb778  jmpr cc_NE,0x0cb77e
0cb77a  bset 0xfd64.0x7
0cb77c  jmpr cc_UC,0x0cb780
0cb77e  LAB_0cb77e: bclr 0xfd64.0x7
0cb780  LAB_0cb780: movb RL1,[r12+]
0cb782  movb 0xe69b,RL1
0cb786  movb RL2,[r12+]
0cb788  movb 0xe69a,RL2
0cb78c  movb RL3,[r12+]
0cb78e  movb 0xe699,RL3
0cb792  movb RL4,[r12+]
0cb794  movb 0xe698,RL4
0cb798  movb RL5,[r12+]
0cb79a  movb 0xe69f,RL5
0cb79e  movb RL1,[r12+]
0cb7a0  movb 0xe69e,RL1
0cb7a4  movb RL1,[r12+]
0cb7a6  movb 0xe69d,RL1
0cb7aa  movb RL1,[r12+]
0cb7ac  movb 0xe69c,RL1
0cb7b0  movb RL1,[r12+]
0cb7b2  movb RL2,[r12+]
0cb7b4  movbz r13,RL2
0cb7b6  movbz r14,RL1
0cb7b8  shl r14,#0x8
0cb7ba  or r13,r14
0cb7bc  mov 0xe41a,r13
0cb7c0  movb RL1,[r12+]
0cb7c2  movb 0xc901,RL1
0cb7c6  mov r13,#0x0
0cb7c8  LAB_0cb7c8: movb RL1,[r12+]
0cb7ca  movb [r13+#0xcb1b],RL1
0cb7ce  add r13,#0x1
0cb7d0  cmp r13,#0x6
0cb7d2  jmpr cc_C,0x0cb7c8
0cb7d4  movb RL1,[r12+]
0cb7d6  movb RL2,[r12+]
0cb7d8  movbz r13,RL2
0cb7da  movbz r14,RL1
0cb7dc  shl r14,#0x8
0cb7de  or r13,r14
0cb7e0  mov 0xe41c,r13
0cb7e4  movb RL1,[r12+]
0cb7e6  movb RL2,[r12+]
0cb7e8  movbz r14,RL2
0cb7ea  movbz r15,RL1
0cb7ec  shl r15,#0x8
0cb7ee  or r14,r15
0cb7f0  mov 0xe420,r14
0cb7f4  movb RL1,[r12+]
0cb7f6  movb RL2,[r12+]
0cb7f8  movbz r15,RL2
0cb7fa  movbz r1,RL1
0cb7fc  shl r1,#0x8
0cb7fe  or r15,r1
0cb800  mov 0xe426,r15
0cb804  mov r13,#0x0
0cb806  LAB_0cb806: movb RL1,[r12+]
0cb808  movb [r13+#0xcb22],RL1
0cb80c  add r13,#0x1
0cb80e  cmp r13,#0x8
0cb812  jmpr cc_C,0x0cb806
0cb814  movb RL1,[r12+]
0cb816  movb 0xcb30,RL1
0cb81a  movb RL2,[r12+]
0cb81c  cmpb RL2,#0xaa
0cb820  jmpr cc_NE,0x0cb826
0cb822  bset 0xfd64.0x8
0cb824  jmpr cc_UC,0x0cb828
0cb826  LAB_0cb826: bclr 0xfd64.0x8
0cb828  LAB_0cb828: movb RL1,[r12+]
0cb82a  movb RL2,[r12+]
0cb82c  movbz r12,RL2
0cb82e  movbz r13,RL1
0cb830  shl r13,#0x8
0cb832  or r12,r13
0cb834  mov 0xe434,r12
0cb838  rets
*/
