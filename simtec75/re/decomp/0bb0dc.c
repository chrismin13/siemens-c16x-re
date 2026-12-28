// fuel_cut_pattern @ 0bb0dc  (324 bytes)

/* How many of every 8 injections are skipped (0xC92F, 8 = full fuel cut) and which (0xF6C2 from
   0x7194A), with steps in and out from 0x71972 (0x7195A only for Easytronic/automatic) and hold
   bytes 0x7233A. Called by eng_state_machine and tq_cyl_cut_apply */

void fuel_cut_pattern(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = v_cyl_cut_pattern;
  if (((v_pwr_flags & 0x800) == 0) ||
     (((v_eng_flags & 0x20) != 0 &&
      (((v_cut_ramp_mode == 0 || ((c_flare_detect_en == '\x01' && ((v_drv_flags & 0x8000) != 0))))
       || ((c_flare_detect_en == '\x02' && ((v_drv_flags & 0x4000) != 0)))))))) {
    v_cyl_cut_pattern = 8;
    v_cut_ramp_hold = '\0';
LAB_0bb11c:
    v_cut_ramp_steps = 0;
  }
  else {
    if (DAT_00cb79 != 0) {
      v_cyl_cut_pattern = DAT_00cb79;
      goto LAB_0bb11c;
    }
    if (v_cut_ramp_mode == 0) {
      v_cyl_cut_pattern = 0;
      goto LAB_0bb1ec;
    }
    if (v_cut_ramp_hold != '\0') goto LAB_0bb1ec;
    if (v_cut_ramp_steps != 0) {
      v_cut_ramp_steps = v_cut_ramp_steps - 1;
      if (((c_fc_steps_alt_easytronic == '\0') || (v_trans_mode != '\x01')) &&
         ((c_fc_steps_alt_auto == '\0' || (v_trans_mode != '\x02')))) {
        uVar2 = *(ushort *)
                 ((uint3)((ushort)v_cut_ramp_mode * 2 + (3 - (ushort)v_cut_ramp_steps) * 6) +
                 0x71972);
      }
      else {
        uVar2 = *(ushort *)
                 ((uint3)((ushort)v_cut_ramp_mode * 2 + (3 - (ushort)v_cut_ramp_steps) * 6) +
                 0x7195a);
      }
      v_inj_skip_req = uVar2 & 0x1ff | 0x8000;
      v_cyl_cut_pattern = (byte)(uVar2 >> 0xc);
      v_cut_ramp_hold =
           *(char *)((uint3)((ushort)v_cut_ramp_mode + (3 - (ushort)v_cut_ramp_steps) * 3) + 0x72339
                    ) + '\b';
      goto LAB_0bb1ec;
    }
    if (v_cut_ramp_mode == 1) {
      v_cyl_cut_pattern = 8;
    }
    else {
      v_cyl_cut_pattern = 0;
    }
  }
  v_cut_ramp_mode = 0;
LAB_0bb1ec:
  if (v_cut_ramp_mode == 0) {
    if (v_cyl_cut_pattern <= bVar1) {
      v_inj_skip_req =
           v_inj_skip_req ^
           (*(ushort *)((uint3)v_cyl_cut_pattern * 2 + 0x7194a) ^ v_inj_skip_req) & 0x7fff;
      return;
    }
    v_inj_skip_req = *(ushort *)((uint3)v_cyl_cut_pattern * 2 + 0x7194a) | 0x8000;
  }
  return;
}


/* ---- disassembly ----
0bb0dc  movb RL1,0xc92f
0bb0e0  jnb 0xfd8a.0xb,0x0bb106
0bb0e4  jnb 0xfdbe.0x5,0x0bb112
0bb0e8  movb RL2,0xcc02
0bb0ec  jmpr cc_EQ,0x0bb106
0bb0ee  movb RL3,0x3e2
0bb0f2  cmpb RL3,#0x1
0bb0f4  jmpr cc_NE,0x0bb0fa
0bb0f6  jb 0xfd40.0xf,0x0bb106
0bb0fa  LAB_0bb0fa: movb RL2,0x3e2
0bb0fe  cmpb RL2,#0x2
0bb100  jmpr cc_NE,0x0bb112
0bb102  jnb 0xfd40.0xe,0x0bb112
0bb106  LAB_0bb106: movb RL2,#0x8
0bb108  movb 0xc92f,RL2
0bb10c  movb 0xcc04,0xff1c
0bb110  jmpr cc_UC,0x0bb11c
0bb112  LAB_0bb112: movb RL2,0xcb79
0bb116  jmpr cc_EQ,0x0bb122
0bb118  movb 0xc92f,RL2
0bb11c  LAB_0bb11c: movb 0xcc03,0xff1c
0bb120  jmpr cc_UC,0x0bb152
0bb122  LAB_0bb122: movb RL2,0xcc02
0bb126  jmpr cc_NE,0x0bb130
0bb128  movb 0xc92f,0xff1c
0bb12c  jmpa cc_UC,0x0bb1ec
0bb130  LAB_0bb130: movb RL2,0xcc04
0bb134  jmpa cc_NE,0x0bb1ec
0bb138  movb RL3,0xcc03
0bb13c  jmpr cc_NE,0x0bb15a
0bb13e  movb RL4,0xcc02
0bb142  cmpb RL4,#0x1
0bb144  jmpr cc_NE,0x0bb14e
0bb146  movb RL5,#0x8
0bb148  movb 0xc92f,RL5
0bb14c  jmpr cc_UC,0x0bb152
0bb14e  LAB_0bb14e: movb 0xc92f,0xff1c
0bb152  LAB_0bb152: movb 0xcc02,0xff1c
0bb156  jmpa cc_UC,0x0bb1ec
0bb15a  LAB_0bb15a: addb 0xcc03,0xff1e
0bb15e  movb RL2,0x4b9
0bb162  jmpr cc_EQ,0x0bb16c
0bb164  movb RL3,0xcbba
0bb168  cmpb RL3,#0x1
0bb16a  jmpr cc_EQ,0x0bb17a
0bb16c  LAB_0bb16c: movb RL2,0x4ba
0bb170  jmpr cc_EQ,0x0bb198
0bb172  movb RL3,0xcbba
0bb176  cmpb RL3,#0x2
0bb178  jmpr cc_NE,0x0bb198
0bb17a  LAB_0bb17a: movbz r13,0xcc02
0bb17e  shl r13,#0x1
0bb180  movbz r14,0xcc03
0bb184  mov r15,#0x3
0bb186  sub r15,r14
0bb188  mov r14,r15
0bb18a  shl r14,#0x2
0bb18c  sub r14,r15
0bb18e  shl r14,#0x1
0bb190  add r13,r14
0bb192  mov r12,[r13+#0x195a]
0bb196  jmpr cc_UC,0x0bb1b4
0bb198  LAB_0bb198: movbz r13,0xcc02
0bb19c  shl r13,#0x1
0bb19e  movbz r14,0xcc03
0bb1a2  mov r15,#0x3
0bb1a4  sub r15,r14
0bb1a6  mov r14,r15
0bb1a8  shl r14,#0x2
0bb1aa  sub r14,r15
0bb1ac  shl r14,#0x1
0bb1ae  add r13,r14
0bb1b0  mov r12,[r13+#0x1972]
0bb1b4  LAB_0bb1b4: mov r13,r12
0bb1b6  and r13,#0x1ff
0bb1ba  bset r13.0xf
0bb1bc  mov 0xf6c2,r13
0bb1c0  and r12,#0xf000
0bb1c4  shr r12,#0xc
0bb1c6  mov r2,r12
0bb1c8  movb 0xc92f,RL2
0bb1cc  movbz r12,0xcc03
0bb1d0  mov r14,#0x3
0bb1d2  sub r14,r12
0bb1d4  mov r12,r14
0bb1d6  shl r12,#0x2
0bb1d8  sub r12,r14
0bb1da  movbz r14,0xcc02
0bb1de  add r14,r12
0bb1e0  movb RL3,[r14+#0x2339]
0bb1e4  addb RL3,#0x8
0bb1e8  movb 0xcc04,RL3
0bb1ec  LAB_0bb1ec: movb RL2,0xcc02
0bb1f0  jmpr cc_NE,0x0bb21e
0bb1f2  cmpb RL1,0xc92f
0bb1f6  jmpr cc_C,0x0bb20e
0bb1f8  movbz r12,0xc92f
0bb1fc  shl r12,#0x1
0bb1fe  mov r13,[r12+#0x194a]
0bb202  xor r13,0xf6c2
0bb206  bclr r13.0xf
0bb208  xor 0xf6c2,r13
0bb20c  rets
0bb20e  LAB_0bb20e: movbz r12,0xc92f
0bb212  shl r12,#0x1
0bb214  mov r13,[r12+#0x194a]
0bb218  bset r13.0xf
0bb21a  mov 0xf6c2,r13
0bb21e  LAB_0bb21e: rets
*/
