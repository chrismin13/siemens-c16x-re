// nvm_load_d384_grp @ 0de348  (266 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* restore the idle-torque adaptation cells 0xD384/0xD386/0xD388/0xD38A/0xD38C/0xD38E/0xD390 from
   adaptive +0x540..+0x54C (0x0de360..) unless reset bit 0xE776.3 (then all 0); then rebuilds the
   32-bit shadow copies 0xD39C..0xD3B2 (0x0de408..). From nvm_app_restore_all (0dcc36) and
   nvm_store_all (0df7d4) */

void nvm_load_d384_grp(void)

{
  if ((v_nvm_reset_mask_a & 8) == 0) {
    _v_idle_adapt_0 = *(undefined2 *)(v_nvm_blk_base + 0x540);
    _v_idle_adapt_2 = *(undefined2 *)(v_nvm_blk_base + 0x542);
    _v_idle_adapt_ac_f = *(undefined2 *)(v_nvm_blk_base + 0x544);
    v_idle_adapt_ac0 = *(undefined2 *)(v_nvm_blk_base + 0x546);
    v_idle_adapt_ac2 = *(undefined2 *)(v_nvm_blk_base + 0x548);
    v_idle_adapt_1 = *(undefined2 *)(v_nvm_blk_base + 0x54a);
    v_idle_adapt_ac1 = *(undefined2 *)(v_nvm_blk_base + 0x54c);
  }
  else {
    _v_idle_adapt_0 = 0;
    _v_idle_adapt_2 = 0;
    _v_idle_adapt_ac_f = 0;
    v_idle_adapt_ac0 = 0;
    v_idle_adapt_ac2 = 0;
    v_idle_adapt_1 = 0;
    v_idle_adapt_ac1 = 0;
  }
  DAT_00d39c = 0;
  DAT_00d39e = _v_idle_adapt_0;
  DAT_00d3a4 = 0;
  DAT_00d3a6 = _v_idle_adapt_2;
  DAT_00d3a8 = 0;
  DAT_00d3aa = v_idle_adapt_ac0;
  DAT_00d3b0 = 0;
  DAT_00d3b2 = v_idle_adapt_ac2;
  DAT_00d3a0 = 0;
  DAT_00d3a2 = v_idle_adapt_1;
  DAT_00d3ac = 0;
  DAT_00d3ae = v_idle_adapt_ac1;
  return;
}


/* ---- disassembly ----
0de348  mov r12,0xe776
0de34c  jb r12.0x3,0x0de3ec
0de350  mov r13,0xe76e
0de354  mov r14,0xe770
0de358  add r13,#0x540
0de35c  addc r14,#0x0
0de35e  exts r14, #0x1
0de360  mov r13,[r13]
0de362  mov 0xd384,r13
0de366  mov r14,0xe76e
0de36a  mov r15,0xe770
0de36e  add r14,#0x542
0de372  addc r15,#0x0
0de374  exts r15, #0x1
0de376  mov r14,[r14]
0de378  mov 0xd388,r14
0de37c  mov r15,0xe76e
0de380  mov r1,0xe770
0de384  add r15,#0x544
0de388  addc r1,#0x0
0de38a  exts r1, #0x1
0de38c  mov r15,[r15]
0de38e  mov 0xd38a,r15
0de392  mov r1,0xe76e
0de396  mov r2,0xe770
0de39a  add r1,#0x546
0de39e  addc r2,#0x0
0de3a0  exts r2, #0x1
0de3a2  mov r1,[r1]
0de3a4  mov 0xd38c,r1
0de3a8  mov r2,0xe76e
0de3ac  mov r3,0xe770
0de3b0  add r2,#0x548
0de3b4  addc r3,#0x0
0de3b6  exts r3, #0x1
0de3b8  mov r2,[r2]
0de3ba  mov 0xd390,r2
0de3be  mov r3,0xe76e
0de3c2  mov r4,0xe770
0de3c6  add r3,#0x54a
0de3ca  addc r4,#0x0
0de3cc  exts r4, #0x1
0de3ce  mov r3,[r3]
0de3d0  mov 0xd386,r3
0de3d4  mov r4,0xe76e
0de3d8  mov r5,0xe770
0de3dc  add r4,#0x54c
0de3e0  addc r5,#0x0
0de3e2  exts r5, #0x1
0de3e4  mov r4,[r4]
0de3e6  mov 0xd38e,r4
0de3ea  jmpr cc_UC,0x0de408
0de3ec  LAB_0de3ec: mov 0xd384,0xff1c
0de3f0  mov 0xd388,0xff1c
0de3f4  mov 0xd38a,0xff1c
0de3f8  mov 0xd38c,0xff1c
0de3fc  mov 0xd390,0xff1c
0de400  mov 0xd386,0xff1c
0de404  mov 0xd38e,0xff1c
0de408  LAB_0de408: mov 0xd39c,0xff1c
0de40c  mov r12,0xd384
0de410  mov 0xd39e,r12
0de414  mov 0xd3a4,0xff1c
0de418  mov r13,0xd388
0de41c  mov 0xd3a6,r13
0de420  mov 0xd3a8,0xff1c
0de424  mov r14,0xd38c
0de428  mov 0xd3aa,r14
0de42c  mov 0xd3b0,0xff1c
0de430  mov r15,0xd390
0de434  mov 0xd3b2,r15
0de438  mov 0xd3a0,0xff1c
0de43c  mov r1,0xd386
0de440  mov 0xd3a2,r1
0de444  mov 0xd3ac,0xff1c
0de448  mov r2,0xd38e
0de44c  mov 0xd3ae,r2
0de450  rets
*/
