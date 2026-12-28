// sys_ols_nvm_load @ 0cbf22  (566 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by sys_app_init (id-independent): restores Oil Life System state from adaptive flash block
   +0xD4..+0xFF */

void sys_ols_nvm_load(void)

{
  byte bVar1;
  undefined2 extraout_r10;
  undefined2 extraout_r10_00;
  undefined2 extraout_r11;
  undefined2 extraout_r11_00;
  ushort uVar2;
  ushort uVar3;
  
  if (((v_nvm_flags & 0x10) == 0) || ((DAT_00fd74 & 0x4000) == 0)) {
    v_ols_limit_mask = 0;
    v_ols_cmd = '\0';
    v_ols_rem_fuel2 = 0;
    v_ols_rem_fuel1 = 0;
    _DAT_00e69c = 0;
    _DAT_00e69e = 0;
    _DAT_00e698 = 0;
    _DAT_00e69a = 0;
    v_ols_rem_days = 0;
    DAT_00e42c = 0;
    v_ols_rem_dist = 0;
    DAT_00e434 = 0;
    bVar1 = 0;
    do {
      (&v_ols_hist_bytes)[bVar1] = 0xff;
      bVar1 = bVar1 + 1;
    } while (bVar1 < 6);
    bVar1 = 0;
    do {
      (&v_ols_diag_pcts)[bVar1] = 0xff;
      bVar1 = bVar1 + 1;
    } while (bVar1 < 8);
    v_ols_life_pct = 0xff;
    DAT_00e418 = 0x3ff;
  }
  else {
    uVar2 = v_nvm_blk_base;
    uVar3 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar2 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar3 = v_nvm_slot_page >> 2;
    }
    DAT_00e42c = *(undefined2 *)(uVar2 + 0xd4);
    v_ols_rem_days = *(undefined2 *)(uVar2 + 0xd6);
    lib_ldl_far();
    _DAT_00e698 = extraout_r10;
    _DAT_00e69a = extraout_r11;
    lib_ldl_far();
    v_ols_rem_fuel2 = *(undefined2 *)(uVar2 + 0xe2);
    v_ols_cmd = *(char *)((uint3)(uVar2 + 0xe4) + (uint3)(uVar3 + (0xff1b < uVar2)) * 0x10000);
    v_ols_rem_fuel1 = *(undefined2 *)(uVar2 + 0xec);
    DAT_00e41e = *(undefined2 *)(uVar2 + 0xee);
    v_ols_rem_dist =
         *(undefined2 *)((uint3)(uVar2 + 0xf0) + (uint3)(uVar3 + (0xff0f < uVar2)) * 0x10000);
    v_ols_limit_mask =
         *(undefined1 *)((uint3)(uVar2 + 0xfa) + (uint3)(uVar3 + (0xff05 < uVar2)) * 0x10000);
    DAT_00e434 = *(undefined2 *)(uVar2 + 0xfe);
    bVar1 = 0;
    _DAT_00e69c = extraout_r10_00;
    _DAT_00e69e = extraout_r11_00;
    do {
      (&v_ols_hist_bytes)[bVar1] =
           *(undefined1 *)
            ((uint3)(uVar2 + 0xe5 + (ushort)bVar1) +
            (uint3)(uVar3 + (0xff1a < uVar2) + (ushort)CARRY2(uVar2 + 0xe5,(ushort)bVar1)) * 0x10000
            );
      bVar1 = bVar1 + 1;
    } while (bVar1 < 6);
    bVar1 = 0;
    do {
      (&v_ols_diag_pcts)[bVar1] =
           *(undefined1 *)
            ((uint3)(uVar2 + 0xf2 + (ushort)bVar1) +
            (uint3)(uVar3 + (0xff0d < uVar2) + (ushort)CARRY2(uVar2 + 0xf2,(ushort)bVar1)) * 0x10000
            );
      bVar1 = bVar1 + 1;
    } while (bVar1 < 8);
    if (*(char *)((uint3)(uVar2 + 0xd8) + (uint3)(uVar3 + (0xff27 < uVar2)) * 0x10000) == -0x56) {
      v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x80;
    }
    else {
      v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xff7f;
    }
    if (*(char *)((uint3)(uVar2 + 0xfb) + (uint3)(uVar3 + (0xff04 < uVar2)) * 0x10000) == -0x56) {
      v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x100;
    }
    else {
      v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfeff;
    }
    if (*(char *)((uint3)(uVar2 + 0xfc) + (uint3)(uVar3 + (0xff03 < uVar2)) * 0x10000) == -0x56) {
      v_diag_ign_flags = v_diag_ign_flags | 0x40;
    }
    else {
      v_diag_ign_flags = v_diag_ign_flags & 0xffbf;
    }
  }
  if (((DAT_00fd74 & 0x4000) == 0) || (v_ols_cmd == -2)) {
    DAT_00cb2e = 0;
  }
  else {
    DAT_00cb2e = 0xff;
  }
  DAT_00e422 = v_odometer_lo;
  DAT_00e424 = v_odometer_hi;
  DAT_00cb31 = v_ect;
  v_ect_start_copy = v_ect;
  DAT_00e420 = DAT_00e41e;
  return;
}


/* ---- disassembly ----
0cbf22  jb 0xfd84.0x4,0x0cbf2a
0cbf26  jmpa cc_UC,0x0cc0b4
0cbf2a  LAB_0cbf2a: jb 0xfd74.0xe,0x0cbf32
0cbf2e  jmpa cc_UC,0x0cc0b4
0cbf32  LAB_0cbf32: jnb 0xfd84.0x6,0x0cbf48
0cbf36  mov r12,0xf68e
0cbf3a  mov r13,0xf690
0cbf3e  mov r14,r13
0cbf40  shl r14,#0xe
0cbf42  or r12,r14
0cbf44  shr r13,#0x2
0cbf46  jmpr cc_UC,0x0cbf50
0cbf48  LAB_0cbf48: mov r12,0xe76e
0cbf4c  mov r13,0xe770
0cbf50  LAB_0cbf50: mov r14,r12
0cbf52  mov r15,r13
0cbf54  add r14,#0xd4
0cbf58  addc r15,#0x0
0cbf5a  exts r15, #0x1
0cbf5c  mov r14,[r14]
0cbf5e  mov 0xe42c,r14
0cbf62  mov r15,r12
0cbf64  mov r1,r13
0cbf66  add r15,#0xd6
0cbf6a  addc r1,#0x0
0cbf6c  exts r1, #0x1
0cbf6e  mov r15,[r15]
0cbf70  mov 0xe42e,r15
0cbf74  mov r4,r12
0cbf76  mov r5,r13
0cbf78  add r4,#0xda
0cbf7c  addc r5,#0x0
0cbf7e  calls 0x0dff00
0cbf82  mov 0xe698,r10
0cbf86  mov 0xe69a,r11
0cbf8a  mov r4,r12
0cbf8c  mov r5,r13
0cbf8e  add r4,#0xde
0cbf92  addc r5,#0x0
0cbf94  calls 0x0dff00
0cbf98  mov 0xe69c,r10
0cbf9c  mov 0xe69e,r11
0cbfa0  mov r1,r12
0cbfa2  mov r2,r13
0cbfa4  add r1,#0xe2
0cbfa8  addc r2,#0x0
0cbfaa  exts r2, #0x1
0cbfac  mov r1,[r1]
0cbfae  mov 0xe41a,r1
0cbfb2  mov r2,r12
0cbfb4  mov r3,r13
0cbfb6  add r2,#0xe4
0cbfba  addc r3,#0x0
0cbfbc  exts r3, #0x1
0cbfbe  movb RL2,[r2]
0cbfc0  movb 0xc901,RL2
0cbfc4  mov r3,r12
0cbfc6  mov r4,r13
0cbfc8  add r3,#0xec
0cbfcc  addc r4,#0x0
0cbfce  exts r4, #0x1
0cbfd0  mov r3,[r3]
0cbfd2  mov 0xe41c,r3
0cbfd6  mov r4,r12
0cbfd8  mov r5,r13
0cbfda  add r4,#0xee
0cbfde  addc r5,#0x0
0cbfe0  exts r5, #0x1
0cbfe2  mov r4,[r4]
0cbfe4  mov 0xe41e,r4
0cbfe8  mov r5,r12
0cbfea  mov r14,r13
0cbfec  add r5,#0xf0
0cbff0  addc r14,#0x0
0cbff2  exts r14, #0x1
0cbff4  mov r14,[r5]
0cbff6  mov 0xe426,r14
0cbffa  mov r5,r12
0cbffc  mov r14,r13
0cbffe  add r5,#0xfa
0cc002  addc r14,#0x0
0cc004  exts r14, #0x1
0cc006  movb RL5,[r5]
0cc008  movb 0xcb30,RL5
0cc00c  mov r14,r12
0cc00e  mov r15,r13
0cc010  add r14,#0xfe
0cc014  addc r15,#0x0
0cc016  exts r15, #0x1
0cc018  mov r14,[r14]
0cc01a  mov 0xe434,r14
0cc01e  movb RL1,#0x0
0cc020  LAB_0cc020: mov r14,r12
0cc022  mov r15,r13
0cc024  add r14,#0xe5
0cc028  addc r15,#0x0
0cc02a  movbz r2,RL1
0cc02c  mov r3,#0x0
0cc02e  add r14,r2
0cc030  addc r15,r3
0cc032  exts r15, #0x1
0cc034  movb RL2,[r14]
0cc036  movbz r14,RL1
0cc038  movb [r14+#0xcb1b],RL2
0cc03c  addb RL1,#0x1
0cc03e  cmpb RL1,#0x6
0cc040  jmpr cc_C,0x0cc020
0cc042  movb RL1,#0x0
0cc044  LAB_0cc044: mov r14,r12
0cc046  mov r15,r13
0cc048  add r14,#0xf2
0cc04c  addc r15,#0x0
0cc04e  movbz r2,RL1
0cc050  mov r3,#0x0
0cc052  add r14,r2
0cc054  addc r15,r3
0cc056  exts r15, #0x1
0cc058  movb RL2,[r14]
0cc05a  movbz r14,RL1
0cc05c  movb [r14+#0xcb22],RL2
0cc060  addb RL1,#0x1
0cc062  cmpb RL1,#0x8
0cc066  jmpr cc_C,0x0cc044
0cc068  mov r14,r12
0cc06a  mov r15,r13
0cc06c  add r14,#0xd8
0cc070  addc r15,#0x0
0cc072  exts r15, #0x1
0cc074  movb RL1,[r14]
0cc076  cmpb RL1,#0xaa
0cc07a  jmpr cc_NE,0x0cc080
0cc07c  bset 0xfd64.0x7
0cc07e  jmpr cc_UC,0x0cc082
0cc080  LAB_0cc080: bclr 0xfd64.0x7
0cc082  LAB_0cc082: mov r14,r12
0cc084  mov r15,r13
0cc086  add r14,#0xfb
0cc08a  addc r15,#0x0
0cc08c  exts r15, #0x1
0cc08e  movb RL1,[r14]
0cc090  cmpb RL1,#0xaa
0cc094  jmpr cc_NE,0x0cc09a
0cc096  bset 0xfd64.0x8
0cc098  jmpr cc_UC,0x0cc09c
0cc09a  LAB_0cc09a: bclr 0xfd64.0x8
0cc09c  LAB_0cc09c: add r12,#0xfc
0cc0a0  addc r13,#0x0
0cc0a2  exts r13, #0x1
0cc0a4  movb RL1,[r12]
0cc0a6  cmpb RL1,#0xaa
0cc0aa  jmpr cc_NE,0x0cc0b0
0cc0ac  bset 0xfd4a.0x6
0cc0ae  jmpr cc_UC,0x0cc11a
0cc0b0  LAB_0cc0b0: bclr 0xfd4a.0x6
0cc0b2  jmpr cc_UC,0x0cc11a
0cc0b4  LAB_0cc0b4: movb 0xcb30,0xff1c
0cc0b8  movb 0xc901,0xff1c
0cc0bc  mov 0xe41a,0xff1c
0cc0c0  mov 0xe41c,0xff1c
0cc0c4  mov 0xe69c,0xff1c
0cc0c8  mov 0xe69e,0xff1c
0cc0cc  mov 0xe698,0xff1c
0cc0d0  mov 0xe69a,0xff1c
0cc0d4  mov 0xe42e,0xff1c
0cc0d8  mov 0xe42c,0xff1c
0cc0dc  mov 0xe426,0xff1c
0cc0e0  mov 0xe420,0xff1c
0cc0e4  mov 0xe434,0xff1c
0cc0e8  movb RL1,#0x0
0cc0ea  LAB_0cc0ea: movb RL2,#0xff
0cc0ee  movbz r12,RL1
0cc0f0  movb [r12+#0xcb1b],RL2
0cc0f4  addb RL1,#0x1
0cc0f6  cmpb RL1,#0x6
0cc0f8  jmpr cc_C,0x0cc0ea
0cc0fa  movb RL1,#0x0
0cc0fc  LAB_0cc0fc: movb RL2,#0xff
0cc100  movbz r12,RL1
0cc102  movb [r12+#0xcb22],RL2
0cc106  addb RL1,#0x1
0cc108  cmpb RL1,#0x8
0cc10c  jmpr cc_C,0x0cc0fc
0cc10e  movb 0xcb21,0xff1e
0cc112  mov r12,#0x3ff
0cc116  mov 0xe418,r12
0cc11a  LAB_0cc11a: jnb 0xfd74.0xe,0x0cc12e
0cc11e  movb RL1,0xc901
0cc122  cmpb RL1,#0xfe
0cc126  jmpr cc_EQ,0x0cc12e
0cc128  movb 0xcb2e,0xff1e
0cc12c  jmpr cc_UC,0x0cc132
0cc12e  LAB_0cc12e: movb 0xcb2e,0xff1c
0cc132  LAB_0cc132: mov r12,0xe6a6
0cc136  mov r13,0xe6a8
0cc13a  mov 0xe422,r12
0cc13e  mov 0xe424,r13
0cc142  movb RL1,0xcb55
0cc146  movb 0xcb31,RL1
0cc14a  movb 0xcb32,RL1
0cc14e  mov r14,0xe41e
0cc152  mov 0xe420,r14
0cc156  rets
*/
