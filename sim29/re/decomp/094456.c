// mon_reaction_eval @ 094456  (338 bytes)

/* slot 3 (40 ms, flow 0xE3C7): OR of 12 L2 faults + WDM 0xFD9A.3/.4 -> 0xFD34.9 (any); heavy
   0xFD34.11 (all inj off) on 0xFD5C.3 (+0xFD9A.8) or 0xFD9A.3/.4; light 0xFD34.10 (limp 2688 rpm)
   otherwise; 0xFD34.12 reversible WDM-only (S75 0a5040) */

void mon_reaction_eval(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  cVar1 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar1 + 'O';
  uVar3 = v_mon_wdm_flags;
  uVar3 = v_mon_wdm_flags;
  uVar3 = PSW;
  uVar2 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 0x10) >> 4 ^ 1) << 6;
  uVar3 = v_mon_reaction_flags;
  uVar3 = PSW;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar3 = PSW;
  uVar2 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
  uVar3 = v_mon_reaction_flags;
  uVar3 = PSW;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar3 = PSW;
  uVar2 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 0x20) >> 5 ^ 1) << 6;
  uVar3 = v_mon_reaction_flags;
  uVar3 = PSW;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar3 = PSW;
  uVar2 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_mon_wdm_flags;
  uVar3 = PSW;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar3 = PSW;
  uVar2 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 0x40) >> 6 ^ 1) << 6;
  uVar3 = v_mon_reaction_flags;
  uVar3 = PSW;
  uVar2 = PSW;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_flags_fd18;
  if ((((((uVar2 & 0x4000) == 0) && (uVar2 = v_mon_flags_fd5c, (uVar2 & 0x10) == 0)) &&
       (uVar2 = v_mon_tq_flags, (uVar2 & 0x20) == 0)) &&
      ((((uVar2 = v_mon_tq_flags, (uVar2 & 0x40) == 0 &&
         (uVar2 = v_mon_tq_flags, (uVar2 & 0x400) == 0)) &&
        ((uVar2 = v_mon_tq_flags, (uVar2 & 0x1000) == 0 &&
         ((uVar2 = v_mon_tq_flags, (uVar2 & 0x800) == 0 &&
          (uVar2 = v_mon_ped_flags, (uVar2 & 0x2000) == 0)))))) &&
       (uVar2 = v_mon_flags_fd52, (uVar2 & 8) == 0)))) &&
     (((uVar2 = v_mon_flags_fd52, (uVar2 & 4) == 0 && (uVar2 = v_mon_tq_flags, (uVar2 & 0x10) == 0))
      && (uVar2 = v_mon_flags_fd5c, (uVar2 & 8) == 0)))) {
    uVar3 = PSW;
    uVar2 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      uVar3 = PSW;
      uVar2 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = v_mon_reaction_flags;
        if ((uVar2 & 0x1000) != 0) {
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xfdff;
          uVar2 = v_mon_cpl_bits_a;
          v_mon_cpl_bits_a = uVar2 | 4;
          uVar2 = v_mon_reaction_flags;
          if ((uVar2 & 0x200) != 0) {
            uVar2 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar2 | 0x80;
            uVar2 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar2 & 0xbfff;
          }
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xf7ff;
          uVar2 = v_mon_cpl_bits_a;
          v_mon_cpl_bits_a = uVar2 | 0x20;
          uVar2 = v_mon_reaction_flags;
          if ((uVar2 & 0x800) != 0) {
            uVar2 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar2 | 0x80;
            uVar2 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar2 & 0xbfff;
          }
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xefff;
          uVar2 = v_mon_cpl_bits_a;
          v_mon_cpl_bits_a = uVar2 | 0x40;
          uVar2 = v_mon_reaction_flags;
          if ((uVar2 & 0x1000) != 0) {
            uVar2 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar2 | 0x80;
            uVar2 = v_mon_cpl_bits_b;
            v_mon_cpl_bits_b = uVar2 & 0xbfff;
          }
        }
      }
      else {
        uVar2 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar2 | 0x1000;
        uVar2 = v_mon_cpl_bits_a;
        v_mon_cpl_bits_a = uVar2 & 0xffbf;
        uVar2 = v_mon_reaction_flags;
        if ((uVar2 & 0x1000) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
        uVar2 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar2 | 0x200;
        uVar2 = v_mon_cpl_bits_a;
        v_mon_cpl_bits_a = uVar2 & 0xfffb;
        uVar2 = v_mon_reaction_flags;
        if ((uVar2 & 0x200) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
        uVar2 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar2 | 0x800;
        uVar2 = v_mon_cpl_bits_a;
        v_mon_cpl_bits_a = uVar2 & 0xffdf;
        uVar2 = v_mon_reaction_flags;
        if ((uVar2 & 0x800) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
      }
      goto LAB_09459c;
    }
  }
  uVar2 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar2 | 0x200;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 & 0xfffb;
  uVar2 = v_mon_reaction_flags;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_flags_fd5c;
  if ((uVar2 & 8) == 0) {
    uVar3 = PSW;
    uVar2 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      uVar3 = PSW;
      uVar2 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar2 | 0x400;
        uVar2 = v_mon_cpl_bits_a;
        v_mon_cpl_bits_a = uVar2 & 0xffef;
        uVar2 = v_mon_reaction_flags;
        if ((uVar2 & 0x400) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
        goto LAB_09459c;
      }
    }
  }
  uVar2 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar2 | 0x800;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 & 0xffdf;
  uVar2 = v_mon_reaction_flags;
  if ((uVar2 & 0x800) == 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_flags_fd5c;
  if ((uVar2 & 8) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x100;
    uVar2 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar2 & 0xfff7;
    uVar2 = v_mon_wdm_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar2 | 0x80;
      uVar2 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar2 & 0xbfff;
    }
  }
LAB_09459c:
  cVar1 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar1 << 4;
  return;
}


/* ---- disassembly ----
094456  movb RL4,#0x4f
09445a  addb 0xe3c7,RL4
09445e  mov r13,#0x0
094460  bmov r13.0x0,0xfd9a.0x3
094464  mov r12,#0x0
094466  bmov r12.0x0,0xfd9a.0x4
09446a  bmovn 0xff10.0x6,0xfdee.0x4
09446e  bcmp 0xfd34.0xa,0xff10.0x6
094472  jnb 0xff10.0x0,0x09447a
094476  bset 0xfd9a.0x7
094478  bclr 0xfdf0.0xe
09447a  LAB_09447a: bmovn 0xff10.0x6,0xfdee.0x2
09447e  bcmp 0xfd34.0x9,0xff10.0x6
094482  jnb 0xff10.0x0,0x09448a
094486  bset 0xfd9a.0x7
094488  bclr 0xfdf0.0xe
09448a  LAB_09448a: bmovn 0xff10.0x6,0xfdee.0x5
09448e  bcmp 0xfd34.0xb,0xff10.0x6
094492  jnb 0xff10.0x0,0x09449a
094496  bset 0xfd9a.0x7
094498  bclr 0xfdf0.0xe
09449a  LAB_09449a: bmovn 0xff10.0x6,0xfdee.0x3
09449e  bcmp 0xfd9a.0x8,0xff10.0x6
0944a2  jnb 0xff10.0x0,0x0944aa
0944a6  bset 0xfd9a.0x7
0944a8  bclr 0xfdf0.0xe
0944aa  LAB_0944aa: bmovn 0xff10.0x6,0xfdee.0x6
0944ae  bcmp 0xfd34.0xc,0xff10.0x6
0944b2  jnb 0xff10.0x0,0x0944ba
0944b6  bset 0xfd9a.0x7
0944b8  bclr 0xfdf0.0xe
0944ba  LAB_0944ba: jb 0xfd18.0xe,0x0944f4
0944be  jb 0xfd5c.0x4,0x0944f4
0944c2  jb 0xfd84.0x5,0x0944f4
0944c6  jb 0xfd84.0x6,0x0944f4
0944ca  jb 0xfd84.0xa,0x0944f4
0944ce  jb 0xfd84.0xc,0x0944f4
0944d2  jb 0xfd84.0xb,0x0944f4
0944d6  jb 0xfd64.0xd,0x0944f4
0944da  jb 0xfd52.0x3,0x0944f4
0944de  jb 0xfd52.0x2,0x0944f4
0944e2  jb 0xfd84.0x4,0x0944f4
0944e6  jb 0xfd5c.0x3,0x0944f4
0944ea  cmp r13,#0x0
0944ec  bmovn 0xff10.0x6,0xff10.0x3
0944f0  jnb 0xff10.0x6,0x094544
0944f4  LAB_0944f4: bset 0xfd34.0x9
0944f6  bclr 0xfdee.0x2
0944f8  jb 0xfd34.0x9,0x094500
0944fc  bset 0xfd9a.0x7
0944fe  bclr 0xfdf0.0xe
094500  LAB_094500: jb 0xfd5c.0x3,0x094518
094504  cmp r13,#0x0
094506  bmovn 0xff10.0x6,0xff10.0x3
09450a  jb 0xff10.0x6,0x094518
09450e  cmp r12,#0x0
094510  bmovn 0xff10.0x6,0xff10.0x3
094514  jnb 0xff10.0x6,0x094536
094518  LAB_094518: bset 0xfd34.0xb
09451a  bclr 0xfdee.0x5
09451c  jb 0xfd34.0xb,0x094524
094520  bset 0xfd9a.0x7
094522  bclr 0xfdf0.0xe
094524  LAB_094524: jnb 0xfd5c.0x3,0x09459c
094528  bset 0xfd9a.0x8
09452a  bclr 0xfdee.0x3
09452c  jb 0xfd9a.0x8,0x09459c
094530  bset 0xfd9a.0x7
094532  bclr 0xfdf0.0xe
094534  jmpr cc_UC,0x09459c
094536  LAB_094536: bset 0xfd34.0xa
094538  bclr 0xfdee.0x4
09453a  jb 0xfd34.0xa,0x09459c
09453e  bset 0xfd9a.0x7
094540  bclr 0xfdf0.0xe
094542  jmpr cc_UC,0x09459c
094544  LAB_094544: cmp r12,#0x0
094546  bmovn 0xff10.0x6,0xff10.0x3
09454a  jnb 0xff10.0x6,0x094574
09454e  bset 0xfd34.0xc
094550  bclr 0xfdee.0x6
094552  jb 0xfd34.0xc,0x09455a
094556  bset 0xfd9a.0x7
094558  bclr 0xfdf0.0xe
09455a  LAB_09455a: bset 0xfd34.0x9
09455c  bclr 0xfdee.0x2
09455e  jb 0xfd34.0x9,0x094566
094562  bset 0xfd9a.0x7
094564  bclr 0xfdf0.0xe
094566  LAB_094566: bset 0xfd34.0xb
094568  bclr 0xfdee.0x5
09456a  jb 0xfd34.0xb,0x09459c
09456e  bset 0xfd9a.0x7
094570  bclr 0xfdf0.0xe
094572  jmpr cc_UC,0x09459c
094574  LAB_094574: jnb 0xfd34.0xc,0x09459c
094578  bclr 0xfd34.0x9
09457a  bset 0xfdee.0x2
09457c  jnb 0xfd34.0x9,0x094584
094580  bset 0xfd9a.0x7
094582  bclr 0xfdf0.0xe
094584  LAB_094584: bclr 0xfd34.0xb
094586  bset 0xfdee.0x5
094588  jnb 0xfd34.0xb,0x094590
09458c  bset 0xfd9a.0x7
09458e  bclr 0xfdf0.0xe
094590  LAB_094590: bclr 0xfd34.0xc
094592  bset 0xfdee.0x6
094594  jnb 0xfd34.0xc,0x09459c
094598  bset 0xfd9a.0x7
09459a  bclr 0xfdf0.0xe
09459c  LAB_09459c: movbz r4,0xe3c7
0945a0  shl r4,#0x4
0945a2  movb 0xe3c7,RL4
0945a6  rets
*/
