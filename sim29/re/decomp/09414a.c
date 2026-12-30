// mon_ext_tq_check @ 09414a  (338 bytes)

/* slot 2 (40 ms, flow 0xE3C6): gated by 0xFD58.15 & 0xFDF4.3 (AT); checks 0xD462==0xD45E, alive
   0xE09D==1, ubatt 0xE382<=0xF3F20 (10.4 V) or !0xFDF4.8, !0xFD84.13; outputs 0xD462>>6->0xE095;
   debounced 0xF3F04(0=off)/0xF3F13(12) -> 0xFD22.0 sub-code 11 (S75 0a5a72) */

void mon_ext_tq_check(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  char cVar7;
  ushort uVar8;
  undefined2 uVar9;
  byte bVar10;
  byte bVar11;
  
  bVar11 = c_mon_ext_tq_hold_cnt;
  cVar6 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar6 + '\a';
  uVar2 = v_mon_enable_flags;
  if (((uVar2 & 0x8000) == 0) || (uVar2 = v_sys_cfg_flags, (uVar2 & 8) == 0)) goto LAB_09428c;
  uVar2 = v_mon_cpl_bits_a;
  uVar8 = PSW;
  PSW = uVar8 & 0xffbf | ((uVar2 & 2) >> 1 ^ 1) << 6;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar4 = v_mon_ext_tq_hold;
  bVar10 = v_mon_ext_tq_hold;
  bVar5 = v_mon_ext_tq_hold_cpl;
  if (bVar10 != (byte)~bVar5) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar10 = v_mon_ext_tq_req;
  bVar5 = v_mon_ext_tq_req_cpl;
  if (bVar10 != (byte)~bVar5) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_tq_flags;
  if (((uVar2 & 0x4000) == 0) || (uVar2 = v_mon_tq_flags, (uVar2 & 0x8000) == 0)) {
    if (bVar4 == 0) {
      bVar10 = 0;
      bVar11 = bVar4;
    }
    else {
      uVar2 = v_tq_tcu_min_air;
      bVar11 = bVar4 - 1;
      if (uVar2 < 0x4000) {
        uVar2 = v_tq_tcu_min_air;
        bVar10 = (byte)(uVar2 >> 6);
      }
      else {
        bVar10 = 0xff;
      }
    }
  }
  else {
    uVar2 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = v_tq_tcu_min_air;
      if (uVar2 < 0x4000) {
        uVar2 = v_tq_tcu_min_air;
        bVar10 = (byte)(uVar2 >> 6);
      }
      else {
        bVar10 = 0xff;
      }
      cVar6 = DAT_00e09d;
      if (cVar6 == '\x01') {
        sVar1 = v_tq_tcu_min_ign;
        sVar3 = v_tq_tcu_min_air;
        if ((sVar1 == sVar3) &&
           (((bVar4 = v_ubatt, bVar4 <= c_mon_ext_tq_ubatt_max ||
             (uVar2 = v_sys_cfg_flags, (uVar2 & 0x100) == 0)) &&
            (uVar2 = v_mon_tq_flags, (uVar2 & 0x2000) == 0)))) {
          mon_cnt_dec(0xe097,0xe09a);
          goto LAB_09424a;
        }
      }
      mon_cnt_inc(0xe097,0xe09a,c_mon_ext_tq_step,c_mon_ext_tq_lim);
      uVar9 = PSW;
    }
    else {
      bVar10 = 0;
      bVar11 = bVar4;
    }
  }
LAB_09424a:
  v_mon_ext_tq_hold = bVar11;
  v_mon_ext_tq_hold_cpl = ~bVar11;
  bVar4 = v_mon_ext_tq_hold;
  if (bVar11 != bVar4) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_ext_tq_req = bVar10;
  v_mon_ext_tq_req_cpl = ~bVar10;
  bVar11 = v_mon_ext_tq_req;
  if (bVar10 != bVar11) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar9 = PSW;
  uVar2 = PSW;
  uVar8 = PSW;
  PSW = uVar8 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  if ((uVar2 & 0x40) != 0) {
    uVar2 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar2 | 1;
    uVar2 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar2 & 0xfffd;
    uVar2 = v_mon_flags_fd22;
    if ((uVar2 & 1) == 0) {
      uVar2 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar2 | 0x80;
      uVar2 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar2 & 0xbfff;
    }
  }
LAB_09428c:
  cVar6 = v_mon_flow_slot2;
  cVar7 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar7 + cVar6;
  return;
}


/* ---- disassembly ----
09414a  mov [-r0],r9
09414c  mov [-r0],r7
09414e  mov [-r0],r6
094150  movb RL4,#0x7
094152  addb 0xe3c6,RL4
094156  jb 0xfd58.0xf,0x09415e
09415a  jmpa cc_UC,0x09428c
09415e  LAB_09415e: jb 0xfdf4.0x3,0x094166
094162  jmpa cc_UC,0x09428c
094166  LAB_094166: mov r9,#0x0
094168  bmov r9.0x0,0xfd22.0x0
09416c  bmovn 0xff10.0x6,0xfdee.0x1
094170  bcmp 0xfd22.0x0,0xff10.0x6
094174  jnb 0xff10.0x0,0x09417c
094178  bset 0xfd9a.0x7
09417a  bclr 0xfdf0.0xe
09417c  LAB_09417c: movb RL7,0xe096
094180  movb RL4,0xe096
094184  movb RL5,0xe099
094188  cplb RL5
09418a  cmpb RL4,RL5
09418c  jmpr cc_EQ,0x094192
09418e  bset 0xfd9a.0x7
094190  bclr 0xfdf0.0xe
094192  LAB_094192: movb RL4,0xe095
094196  movb RL4,0xe095
09419a  movb RL5,0xe098
09419e  cplb RL5
0941a0  cmpb RL4,RL5
0941a2  jmpr cc_EQ,0x0941a8
0941a4  bset 0xfd9a.0x7
0941a6  bclr 0xfdf0.0xe
0941a8  LAB_0941a8: jnb 0xfd84.0xe,0x094228
0941ac  jnb 0xfd84.0xf,0x094228
0941b0  cmp r9,#0x0
0941b2  bmovn 0xff10.0x6,0xff10.0x3
0941b6  jb 0xff10.0x6,0x094224
0941ba  movb RL7,0x3f48
0941be  mov r4,0xd462
0941c2  cmp r4,#0x3fff
0941c6  jmpr cc_ULE,0x0941ce
0941c8  movb RL6,#0xff
0941cc  jmpr cc_UC,0x0941d6
0941ce  LAB_0941ce: mov r4,0xd462
0941d2  shr r4,#0x6
0941d4  movb RL6,RL4
0941d6  LAB_0941d6: movb RL4,0xe09d
0941da  cmpb RL4,#0x1
0941dc  jmpr cc_NE,0x0941fa
0941de  mov r4,0xd45e
0941e2  cmp r4,0xd462
0941e6  jmpr cc_NE,0x0941fa
0941e8  movb RL4,0xe382
0941ec  cmpb RL4,0x3f20
0941f0  jmpr cc_ULE,0x0941f6
0941f2  jb 0xfdf4.0x8,0x0941fa
0941f6  LAB_0941f6: jnb 0xfd84.0xd,0x094216
0941fa  LAB_0941fa: mov r12,#0xe097
0941fe  mov r13,#0xe09a
094202  movbz r14,0x3f04
094206  movbz r15,0x3f13
09420a  calls 0x094002
09420e  mov r9,#0x0
094210  bmov r9.0x0,0xff10.0x6
094214  jmpr cc_UC,0x09424a
094216  LAB_094216: mov r12,#0xe097
09421a  mov r13,#0xe09a
09421e  calls 0x094046
094222  jmpr cc_UC,0x09424a
094224  LAB_094224: movb RL6,#0x0
094226  jmpr cc_UC,0x09424a
094228  LAB_094228: cmpb RL7,#0x0
09422a  jmpr cc_ULE,0x094248
09422c  subb RL7,#0x1
09422e  mov r4,0xd462
094232  cmp r4,#0x3fff
094236  jmpr cc_ULE,0x09423e
094238  movb RL6,#0xff
09423c  jmpr cc_UC,0x09424a
09423e  LAB_09423e: mov r4,0xd462
094242  shr r4,#0x6
094244  movb RL6,RL4
094246  jmpr cc_UC,0x09424a
094248  LAB_094248: movb RL6,#0x0
09424a  LAB_09424a: movb 0xe096,RL7
09424e  movb RL4,RL7
094250  cplb RL4
094252  movb 0xe099,RL4
094256  cmpb RL7,0xe096
09425a  jmpr cc_EQ,0x094260
09425c  bset 0xfd9a.0x7
09425e  bclr 0xfdf0.0xe
094260  LAB_094260: movb 0xe095,RL6
094264  movb RL4,RL6
094266  cplb RL4
094268  movb 0xe098,RL4
09426c  cmpb RL6,0xe095
094270  jmpr cc_EQ,0x094276
094272  bset 0xfd9a.0x7
094274  bclr 0xfdf0.0xe
094276  LAB_094276: cmp r9,#0x0
094278  bmovn 0xff10.0x6,0xff10.0x3
09427c  jnb 0xff10.0x6,0x09428c
094280  bset 0xfd22.0x0
094282  bclr 0xfdee.0x1
094284  jb 0xfd22.0x0,0x09428c
094288  bset 0xfd9a.0x7
09428a  bclr 0xfdf0.0xe
09428c  LAB_09428c: movb RL4,0xe3c6
094290  addb 0xe3c6,RL4
094294  mov r6,[r0+]
094296  mov r7,[r0+]
094298  mov r9,[r0+]
09429a  rets
*/
