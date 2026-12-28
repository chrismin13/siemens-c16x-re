// mon_rpm_check @ 0a5506  (236 bytes)

/* WARNING: Removing unreachable block (ram,0x0a559e) */
/* WARNING: Removing unreachable block (ram,0x0a55ca) */
/* WARNING: Removing unreachable block (ram,0x0a55de) */
/* slot 0 (40 ms): independent rpm/32 = round(703125 / tooth period 0xF744) -> 0xC1E8; |0xCADA -
   0xC1E8| > 0x73A29 (11 = 352 rpm) (or 0xCADA > 21 when 0xF744=0xFFFF) debounced 0x73A08/0x73A17
   (1/12) -> fault 0xFD28.8 (sub-code 2); 0xC1E6 = max when faulted else 0xCADA */

void mon_rpm_check(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  
  bVar2 = v_rpm32;
  v_mon_flow_cnt0 = v_mon_flow_cnt0 + 0xd;
  uVar1 = (v_mon_faults_cpl & 0x200) >> 9 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if ((bool)((byte)(v_mon_faults_c >> 8) & 1 ^ (byte)uVar1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_rpm != (byte)~DAT_00c1e9) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_tooth_period_x120 == -1) {
    bVar3 = 0;
    v_mon_rpm_tooth = 0;
    if (c_mon_rpm_tol + 10 < (ushort)v_rpm32) {
LAB_0a557e:
      mon_cnt_inc(0xc1e7,0xc1ea,c_mon_rpm_step,c_mon_rpm_limit);
      if ((PSW & 0x40) != 0) {
        v_mon_faults_c = v_mon_faults_c | 0x100;
        v_mon_faults_cpl = v_mon_faults_cpl & 0xfdff;
      }
      goto LAB_0a55b0;
    }
  }
  else {
    uVar5 = lib_div_u32_u16_rnd_sat(0xba95,10,v_tooth_period_x120);
    bVar3 = lib_u16_to_u8_sat(uVar5);
    v_mon_rpm_tooth = bVar3;
    bVar4 = lib_absdiff_u8(bVar2,bVar3);
    if (c_mon_rpm_tol < bVar4) goto LAB_0a557e;
  }
  mon_cnt_dec(0xc1e7,0xc1ea);
LAB_0a55b0:
  if (((v_mon_faults_c & 0x100) == 0) || (v_mon_rpm = bVar3, bVar3 <= bVar2)) {
    v_mon_rpm = bVar2;
  }
  DAT_00c1e9 = ~v_mon_rpm;
  v_mon_flow_cnt0 = v_mon_flow_cnt0 >> 2;
  return;
}


/* ---- disassembly ----
0a5506  mov [-r0],r7
0a5508  mov [-r0],r6
0a550a  movb RL1,#0xd
0a550c  addb 0xcf05,RL1
0a5510  bmovn 0xff10.0x6,0xfdfa.0x9
0a5514  bcmp 0xfd28.0x8,0xff10.0x6
0a5518  jmpr cc_NN,0x0a551e
0a551a  bset 0xfd94.0x7
0a551c  bclr 0xfdfe.0xb
0a551e  LAB_0a551e: movb RL6,0xc1e6
0a5522  movb RL7,0xc1e9
0a5526  cplb RL7
0a5528  cmpb RL6,RL7
0a552a  jmpr cc_EQ,0x0a5530
0a552c  bset 0xfd94.0x7
0a552e  bclr 0xfdfe.0xb
0a5530  LAB_0a5530: movb RL6,0xcada
0a5534  mov r12,0xf744
0a5538  cmp r12,#0xffff
0a553c  jmpr cc_NC,0x0a5568
0a553e  mov r7,r12
0a5540  mov r12,#0xba95
0a5544  mov r13,#0xa
0a5546  mov r14,r7
0a5548  calls 0x0a4528
0a554c  mov r12,r4
0a554e  calls 0x0a4c94
0a5552  movb RL7,RL4
0a5554  movb 0xc1e8,RL7
0a5558  movbz r12,RL6
0a555a  movbz r13,RL7
0a555c  calls 0x0a4e82
0a5560  cmpb RL4,0x3a29
0a5564  jmpr cc_ULE,0x0a55a4
0a5566  jmpr cc_UC,0x0a557e
0a5568  LAB_0a5568: movb RL1,#0x0
0a556a  movb RL7,RL1
0a556c  movb 0xc1e8,RL7
0a5570  movbz r12,0x3a29
0a5574  add r12,#0xa
0a5578  movbz r13,RL6
0a557a  cmp r12,r13
0a557c  jmpr cc_NC,0x0a55a4
0a557e  LAB_0a557e: mov r12,#0xc1e7
0a5582  mov r13,#0xc1ea
0a5586  movbz r14,0x3a08
0a558a  movbz r15,0x3a17
0a558e  calls 0x0a4f16
0a5592  jnb 0xff10.0x6,0x0a55b0
0a5596  bset 0xfd28.0x8
0a5598  bclr 0xfdfa.0x9
0a559a  jb 0xfd28.0x8,0x0a55b0
0a559e  bset 0xfd94.0x7
0a55a0  bclr 0xfdfe.0xb
0a55a2  jmpr cc_UC,0x0a55b0
0a55a4  LAB_0a55a4: mov r12,#0xc1e7
0a55a8  mov r13,#0xc1ea
0a55ac  calls 0x0a4f50
0a55b0  LAB_0a55b0: jnb 0xfd28.0x8,0x0a55cc
0a55b4  cmpb RL7,RL6
0a55b6  jmpr cc_ULE,0x0a55cc
0a55b8  movb 0xc1e6,RL7
0a55bc  movb RL6,RL7
0a55be  cplb RL6
0a55c0  movb 0xc1e9,RL6
0a55c4  cmpb RL7,0xc1e6
0a55c8  jmpr cc_EQ,0x0a55e2
0a55ca  jmpr cc_UC,0x0a55de
0a55cc  LAB_0a55cc: movb 0xc1e6,RL6
0a55d0  movb RL7,RL6
0a55d2  cplb RL7
0a55d4  movb 0xc1e9,RL7
0a55d8  cmpb RL6,0xc1e6
0a55dc  jmpr cc_EQ,0x0a55e2
0a55de  LAB_0a55de: bset 0xfd94.0x7
0a55e0  bclr 0xfdfe.0xb
0a55e2  LAB_0a55e2: movbz r6,0xcf05
0a55e6  shr r6,#0x2
0a55e8  movb 0xcf05,RL6
0a55ec  mov r6,[r0+]
0a55ee  mov r7,[r0+]
0a55f0  rets
*/
