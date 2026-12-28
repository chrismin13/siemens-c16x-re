// mon_reaction_eval @ 0a5040  (318 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5156) */
/* WARNING: Removing unreachable block (ram,0x0a5162) */
/* WARNING: Removing unreachable block (ram,0x0a5110) */
/* WARNING: Removing unreachable block (ram,0x0a50dc) */
/* WARNING: Removing unreachable block (ram,0x0a5130) */
/* WARNING: Removing unreachable block (ram,0x0a513c) */
/* slot 3 (40 ms): OR of 12 L2 faults + 0xFD94.3/.4 -> 0xFD20.11 (any fault); heavy 0xFD20.13 (all
   injectors off via 0baece) on 0xFD22.6 (+0xFD94.8), 0xFD94.3, or 0xFD94.4; light 0xFD20.12
   (0xC804=0x10 + 1504 rpm limiter) otherwise; 0xFD20.14 = reversible WDM-requested heavy reaction
    */

void mon_reaction_eval(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar2 = PSW & 0xffbf;
  bVar4 = (byte)(v_mon_faults_a >> 8);
  if ((bool)((bVar4 & 0x10) >> 4 ^ (byte)((v_mon_faults_cpl & 8) >> 3) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((bVar4 & 8) >> 3 ^ (byte)((v_mon_faults_cpl & 2) >> 1) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((bVar4 & 0x20) >> 5 ^ (byte)((v_mon_faults_cpl & 0x10) >> 4) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((byte)(v_mon_status >> 8) & 1 ^ (byte)((v_mon_faults_cpl & 4) >> 2) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar3 = (v_mon_faults_cpl & 0x20) >> 5 ^ 1;
  uVar1 = uVar2 | uVar3 << 6;
  if ((bool)((bVar4 & 0x40) >> 6 ^ (byte)uVar3)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (((((((v_mon_faults_a & 1) == 0) && ((v_mon_faults_c & 0x100) == 0)) &&
        ((v_tq_flags2 & 0x100) == 0)) &&
       ((((v_tq_flags2 & 0x200) == 0 && ((v_tq_flags & 4) == 0)) &&
        (((v_tq_flags & 0x20) == 0 &&
         (((v_tq_flags & 0x10) == 0 && ((v_mon_faults_c & 0x200) == 0)))))))) &&
      ((v_mon_faults_b & 0x20) == 0)) &&
     (((((v_mon_faults_b & 0x10) == 0 && ((v_mon_faults_c & 0x8000) == 0)) &&
       ((v_mon_faults_b & 0x40) == 0)) &&
      (uVar3 = (PSW & 8) >> 3 ^ 1, uVar1 = uVar2 | uVar3 << 6, uVar3 == 0)))) {
    uVar1 = (PSW & 8) >> 3 ^ 1;
    PSW = uVar2 | uVar1 << 6;
    if (uVar1 == 0) {
      uVar2 = v_mon_faults_cpl;
      if ((v_mon_faults_a & 0x4000) != 0) {
        v_mon_faults_a = v_mon_faults_a & 0x97ff;
        uVar2 = v_mon_faults_cpl | 0x32;
      }
      goto LAB_0a5172;
    }
    v_mon_faults_a = v_mon_faults_a | 0x6800;
    uVar2 = v_mon_faults_cpl & 0xffcd;
    uVar1 = v_mon_faults_a & 0x2000;
joined_r0x0a5144:
    if (uVar1 == 0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
  }
  else {
    PSW = uVar1;
    uVar2 = PSW;
    if ((v_mon_faults_b & 0x40) == 0) {
      uVar1 = (PSW & 8) >> 3 ^ 1;
      uVar2 = PSW & 0xffbf | uVar1 << 6;
      if ((uVar1 == 0) &&
         (uVar1 = (PSW & 8) >> 3 ^ 1, PSW = PSW & 0xffbf | uVar1 << 6, uVar2 = PSW, uVar1 == 0)) {
        v_mon_faults_a = v_mon_faults_a | 0x1800;
        uVar2 = v_mon_faults_cpl & 0xfff5;
        uVar1 = v_mon_faults_a & 0x1000;
        goto joined_r0x0a5144;
      }
    }
    PSW = uVar2;
    v_mon_faults_a = v_mon_faults_a | 0x2800;
    if ((v_mon_faults_a & 0x2000) == 0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar2 = v_mon_faults_cpl & 0xffed;
    if ((v_mon_faults_b & 0x40) != 0) {
      v_mon_status = v_mon_status | 0x100;
      uVar2 = v_mon_faults_cpl & 0xffe9;
    }
  }
LAB_0a5172:
  v_mon_faults_cpl = uVar2;
  v_mon_flow_cnt3 = (v_mon_flow_cnt3 + 'O') * '\x10';
  return;
}


/* ---- disassembly ----
0a5040  movb RL1,#0x4f
0a5044  addb 0xcf08,RL1
0a5048  mov r12,#0x0
0a504a  bmov r12.0x0,0xfd94.0x3
0a504e  mov r13,#0x0
0a5050  bmov r13.0x0,0xfd94.0x4
0a5054  bmovn 0xff10.0x6,0xfdfa.0x3
0a5058  bcmp 0xfd20.0xc,0xff10.0x6
0a505c  jmpr cc_NN,0x0a5062
0a505e  bset 0xfd94.0x7
0a5060  bclr 0xfdfe.0xb
0a5062  LAB_0a5062: bmovn 0xff10.0x6,0xfdfa.0x1
0a5066  bcmp 0xfd20.0xb,0xff10.0x6
0a506a  jmpr cc_NN,0x0a5070
0a506c  bset 0xfd94.0x7
0a506e  bclr 0xfdfe.0xb
0a5070  LAB_0a5070: bmovn 0xff10.0x6,0xfdfa.0x4
0a5074  bcmp 0xfd20.0xd,0xff10.0x6
0a5078  jmpr cc_NN,0x0a507e
0a507a  bset 0xfd94.0x7
0a507c  bclr 0xfdfe.0xb
0a507e  LAB_0a507e: bmovn 0xff10.0x6,0xfdfa.0x2
0a5082  bcmp 0xfd94.0x8,0xff10.0x6
0a5086  jmpr cc_NN,0x0a508c
0a5088  bset 0xfd94.0x7
0a508a  bclr 0xfdfe.0xb
0a508c  LAB_0a508c: bmovn 0xff10.0x6,0xfdfa.0x5
0a5090  bcmp 0xfd20.0xe,0xff10.0x6
0a5094  jmpr cc_NN,0x0a509a
0a5096  bset 0xfd94.0x7
0a5098  bclr 0xfdfe.0xb
0a509a  LAB_0a509a: jb 0xfd20.0x0,0x0a50d4
0a509e  jb 0xfd28.0x8,0x0a50d4
0a50a2  jb 0xfd6e.0x8,0x0a50d4
0a50a6  jb 0xfd6e.0x9,0x0a50d4
0a50aa  jb 0xfd70.0x2,0x0a50d4
0a50ae  jb 0xfd70.0x5,0x0a50d4
0a50b2  jb 0xfd70.0x4,0x0a50d4
0a50b6  jb 0xfd28.0x9,0x0a50d4
0a50ba  jb 0xfd22.0x5,0x0a50d4
0a50be  jb 0xfd22.0x4,0x0a50d4
0a50c2  jb 0xfd28.0xf,0x0a50d4
0a50c6  jb 0xfd22.0x6,0x0a50d4
0a50ca  cmp r12,#0x0
0a50cc  bmovn 0xff10.0x6,0xff10.0x3
0a50d0  jnb 0xff10.0x6,0x0a511e
0a50d4  LAB_0a50d4: bset 0xfd20.0xb
0a50d6  bclr 0xfdfa.0x1
0a50d8  jb 0xfd20.0xb,0x0a50e0
0a50dc  bset 0xfd94.0x7
0a50de  bclr 0xfdfe.0xb
0a50e0  LAB_0a50e0: jb 0xfd22.0x6,0x0a50f8
0a50e4  cmp r12,#0x0
0a50e6  bmovn 0xff10.0x6,0xff10.0x3
0a50ea  jb 0xff10.0x6,0x0a50f8
0a50ee  cmp r13,#0x0
0a50f0  bmovn 0xff10.0x6,0xff10.0x3
0a50f4  jnb 0xff10.0x6,0x0a5114
0a50f8  LAB_0a50f8: bset 0xfd20.0xd
0a50fa  bclr 0xfdfa.0x4
0a50fc  jb 0xfd20.0xd,0x0a5104
0a5100  bset 0xfd94.0x7
0a5102  bclr 0xfdfe.0xb
0a5104  LAB_0a5104: jnb 0xfd22.0x6,0x0a5172
0a5108  bset 0xfd94.0x8
0a510a  bclr 0xfdfa.0x2
0a510c  jb 0xfd94.0x8,0x0a5172
0a5110  jmpa cc_UC,0x0a516e
0a5114  LAB_0a5114: bset 0xfd20.0xc
0a5116  bclr 0xfdfa.0x3
0a5118  jb 0xfd20.0xc,0x0a5172
0a511c  jmpr cc_UC,0x0a516e
0a511e  LAB_0a511e: cmp r13,#0x0
0a5120  bmovn 0xff10.0x6,0xff10.0x3
0a5124  jnb 0xff10.0x6,0x0a514a
0a5128  bset 0xfd20.0xe
0a512a  bclr 0xfdfa.0x5
0a512c  jb 0xfd20.0xe,0x0a5134
0a5130  bset 0xfd94.0x7
0a5132  bclr 0xfdfe.0xb
0a5134  LAB_0a5134: bset 0xfd20.0xb
0a5136  bclr 0xfdfa.0x1
0a5138  jb 0xfd20.0xb,0x0a5140
0a513c  bset 0xfd94.0x7
0a513e  bclr 0xfdfe.0xb
0a5140  LAB_0a5140: bset 0xfd20.0xd
0a5142  bclr 0xfdfa.0x4
0a5144  jb 0xfd20.0xd,0x0a5172
0a5148  jmpr cc_UC,0x0a516e
0a514a  LAB_0a514a: jnb 0xfd20.0xe,0x0a5172
0a514e  bclr 0xfd20.0xb
0a5150  bset 0xfdfa.0x1
0a5152  jnb 0xfd20.0xb,0x0a515a
0a5156  bset 0xfd94.0x7
0a5158  bclr 0xfdfe.0xb
0a515a  LAB_0a515a: bclr 0xfd20.0xd
0a515c  bset 0xfdfa.0x4
0a515e  jnb 0xfd20.0xd,0x0a5166
0a5162  bset 0xfd94.0x7
0a5164  bclr 0xfdfe.0xb
0a5166  LAB_0a5166: bclr 0xfd20.0xe
0a5168  bset 0xfdfa.0x5
0a516a  jnb 0xfd20.0xe,0x0a5172
0a516e  LAB_0a516e: bset 0xfd94.0x7
0a5170  bclr 0xfdfe.0xb
0a5172  LAB_0a5172: movbz r1,0xcf08
0a5176  shl r1,#0x4
0a5178  movb 0xcf08,RL1
0a517c  rets
*/
