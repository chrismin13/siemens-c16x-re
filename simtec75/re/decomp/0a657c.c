// mon_fault_report @ 0a657c  (730 bytes)

/* slot 3 end: selects active L2 fault, writes sub-code 0xCAB7 (1..15) and freeze bytes
   0xCAB8-0xCABA, calls 0b6f98 fault id 0x45 (DTC 26 38) symptom 4 (1 torque check, 2 limp rpm) */

void mon_fault_report(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if ((v_mon_faults_a & 1) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = (byte)(((v_mon_enable & 0x40) >> 6) << 5) | 1;
    v_mon_freeze_1 = DAT_00cf13;
    v_mon_freeze_2 = v_wdm_rx_byte;
    v_mon_freeze_3 = v_ubatt;
  }
  if ((v_mon_faults_c & 0x100) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = (byte)(((v_mon_enable & 0x40) >> 6) << 5) | 2;
    v_mon_freeze_1 = v_rpm32;
    v_mon_freeze_2 = v_tooth_period_x120._1_1_;
    v_mon_freeze_3 = v_crk_sync_state;
  }
  if ((v_tq_flags & 4) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = 3;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = v_mon_tq_loss._1_1_;
    v_mon_freeze_3 = v_mon_coolant;
  }
  if ((v_mon_faults_c & 0x200) != 0) {
    uVar1 = 4;
    v_mon_freeze_code =
         (byte)(((v_mon_enable & 0x40) >> 6) << 5) | (byte)(((v_mon_enable & 0x100) >> 8) << 6) | 4;
    v_mon_freeze_1 = v_pedal_pos;
    v_mon_freeze_2 = (byte)((DAT_00f9bc & 0x3ff) >> 2);
    v_mon_freeze_3 = (byte)((DAT_00f9ba & 0x3ff) >> 2);
  }
  if ((v_mon_faults_b & 0x20) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = 5;
    v_mon_freeze_1 = (undefined1)(v_thr_angle >> 6);
    v_mon_freeze_2 = v_mon_tps1;
    v_mon_freeze_3 = v_mon_tps2;
  }
  if ((v_mon_faults_b & 0x10) != 0) {
    uVar1 = 4;
    v_mon_freeze_code =
         (byte)(((DAT_00fda4 & 0x1000) >> 0xc) << 5) | (byte)(((DAT_00fda4 & 0x2000) >> 0xd) << 6) |
         6;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = v_mon_load_main;
    v_mon_freeze_3 = v_mon_load_model_f._1_1_;
  }
  if ((v_can_flags & 0x100) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = 7;
    v_mon_freeze_1 = v_mon_esp_tq_inc;
    v_mon_freeze_2 = DAT_00c797;
    v_mon_freeze_3 = v_ubatt;
  }
  if ((v_cru_flags2 & 0x40) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = 8;
    v_mon_freeze_1 = v_veh_speed_f._1_1_;
    v_mon_freeze_2 = DAT_00c7cd;
    v_mon_freeze_3 = (byte)(v_mon_enable >> 8) & 1;
  }
  if ((v_tq_flags2 & 0x200) != 0) {
    uVar1 = 4;
    v_mon_freeze_code =
         (byte)(((v_mon_enable & 0x1000) >> 0xc) << 5) | (byte)(((v_idle_cl_flags & 4) >> 2) << 6) |
         (byte)(((v_eng_flags & 4) >> 2) << 7) | 0xb;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = DAT_00cb85;
    v_mon_freeze_3 = v_mon_idle_tq_i._1_1_;
  }
  if ((v_tq_flags2 & 0x100) != 0) {
    uVar1 = 4;
    v_mon_freeze_code =
         (byte)(((v_mon_enable & 0x800) >> 0xb) << 5) | (byte)(((v_idle_cl_flags & 4) >> 2) << 6) |
         (byte)(((v_eng_flags & 4) >> 2) << 7) | 0xc;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = DAT_00cb82;
    v_mon_freeze_3 = v_mon_idle_tq_p._1_1_;
  }
  if ((v_tq_flags & 0x10) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = (byte)(((v_mon_enable & 0x40) >> 6) << 5) | 0xd;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = v_mon_tq_max._1_1_;
    v_mon_freeze_3 = v_mon_tq_max_excess._1_1_;
  }
  if ((v_tq_flags & 0x20) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = (byte)((v_tq_ctrl_flags & 1) << 5) | DAT_00cb96 << 6 | 0xe;
    v_mon_freeze_1 = v_mon_idle_err_f;
    v_mon_freeze_2 = v_mon_tq_min._1_1_;
    v_mon_freeze_3 = v_mon_coolant;
  }
  if ((v_can_flags & 0x200) != 0) {
    uVar1 = 4;
    v_mon_freeze_code = 0xf;
    v_mon_freeze_1 = v_mon_tcu_tq_inc;
    v_mon_freeze_2 = DAT_00c799;
    v_mon_freeze_3 = v_ubatt;
  }
  if ((v_mon_faults_c & 0x8000) != 0) {
    uVar1 = 1;
    v_mon_freeze_code = 9;
    v_mon_freeze_1 = v_mon_tq_permitted._1_1_;
    v_mon_freeze_2 = v_mon_tq_actual;
    v_mon_freeze_3 = v_mon_pedal;
  }
  if ((v_mon_faults_b & 0x40) != 0) {
    uVar1 = 2;
    v_mon_freeze_code = 10;
    v_mon_freeze_1 = v_mon_rpm;
    v_mon_freeze_2 = (byte)v_inj_evt_flags & 0x3f;
    v_mon_freeze_3 = 0;
  }
  obd_fault_report(0x45,uVar1);
  DAT_00fda6 = DAT_00fda6 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  return;
}


/* ---- disassembly ----
0a657c  movb RL1,#0x0
0a657e  jnb 0xfd20.0x0,0x0a65aa
0a6582  movb RL1,#0x4
0a6584  mov r2,#0x0
0a6586  bmov r2.0x0,0xfd5c.0x6
0a658a  shl r2,#0x5
0a658c  bset r2.0x0
0a658e  movb 0xcab7,RL2
0a6592  movb RL3,0xcf13
0a6596  movb 0xcab8,RL3
0a659a  movb RL4,0xcf11
0a659e  movb 0xcab9,RL4
0a65a2  movb RL5,0xcd3a
0a65a6  movb 0xcaba,RL5
0a65aa  LAB_0a65aa: jnb 0xfd28.0x8,0x0a65d6
0a65ae  movb RL1,#0x4
0a65b0  mov r2,#0x0
0a65b2  bmov r2.0x0,0xfd5c.0x6
0a65b6  shl r2,#0x5
0a65b8  bset r2.0x1
0a65ba  movb 0xcab7,RL2
0a65be  movb RL3,0xcada
0a65c2  movb 0xcab8,RL3
0a65c6  movb RL4,0xf745
0a65ca  movb 0xcab9,RL4
0a65ce  movb RL5,0xf3be
0a65d2  movb 0xcaba,RL5
0a65d6  LAB_0a65d6: jnb 0xfd70.0x2,0x0a65fa
0a65da  movb RL1,#0x4
0a65dc  movb RL2,#0x3
0a65de  movb 0xcab7,RL2
0a65e2  movb RL3,0xc1e6
0a65e6  movb 0xcab8,RL3
0a65ea  movb RL4,0xe5bf
0a65ee  movb 0xcab9,RL4
0a65f2  movb RL5,0xc1f1
0a65f6  movb 0xcaba,RL5
0a65fa  LAB_0a65fa: jnb 0xfd28.0x9,0x0a6640
0a65fe  movb RL1,#0x4
0a6600  mov r2,#0x0
0a6602  bmov r2.0x0,0xfd5c.0x6
0a6606  shl r2,#0x5
0a6608  mov r3,#0x0
0a660a  bmov r3.0x0,0xfd5c.0x8
0a660e  shl r3,#0x6
0a6610  orb RL2,RL3
0a6612  bset r2.0x2
0a6614  movb 0xcab7,RL2
0a6618  movb RL3,0xcb35
0a661c  movb 0xcab8,RL3
0a6620  mov r12,0xf9bc
0a6624  and r12,#0x3ff
0a6628  shr r12,#0x2
0a662a  mov r4,r12
0a662c  movb 0xcab9,RL4
0a6630  mov r12,0xf9ba
0a6634  and r12,#0x3ff
0a6638  shr r12,#0x2
0a663a  mov r5,r12
0a663c  movb 0xcaba,RL5
0a6640  LAB_0a6640: jnb 0xfd22.0x5,0x0a6668
0a6644  movb RL1,#0x4
0a6646  movb RL2,#0x5
0a6648  movb 0xcab7,RL2
0a664c  mov r12,0xd0bc
0a6650  shr r12,#0x6
0a6652  mov r3,r12
0a6654  movb 0xcab8,RL3
0a6658  movb RL4,0xc1c0
0a665c  movb 0xcab9,RL4
0a6660  movb RL5,0xc1c1
0a6664  movb 0xcaba,RL5
0a6668  LAB_0a6668: jnb 0xfd22.0x4,0x0a669e
0a666c  movb RL1,#0x4
0a666e  mov r2,#0x0
0a6670  bmov r2.0x0,0xfda4.0xc
0a6674  shl r2,#0x5
0a6676  mov r3,#0x0
0a6678  bmov r3.0x0,0xfda4.0xd
0a667c  shl r3,#0x6
0a667e  orb RL2,RL3
0a6680  orb RL2,#0x6
0a6682  movb 0xcab7,RL2
0a6686  movb RL3,0xc1e6
0a668a  movb 0xcab8,RL3
0a668e  movb RL4,0xc1c2
0a6692  movb 0xcab9,RL4
0a6696  movb RL5,0xcc71
0a669a  movb 0xcaba,RL5
0a669e  LAB_0a669e: jnb 0xfd36.0x8,0x0a66c2
0a66a2  movb RL1,#0x4
0a66a4  movb RL2,#0x7
0a66a6  movb 0xcab7,RL2
0a66aa  movb RL3,0xc796
0a66ae  movb 0xcab8,RL3
0a66b2  movb RL4,0xc797
0a66b6  movb 0xcab9,RL4
0a66ba  movb RL5,0xcd3a
0a66be  movb 0xcaba,RL5
0a66c2  LAB_0a66c2: jnb 0xfd3e.0x6,0x0a66e8
0a66c6  movb RL1,#0x4
0a66c8  movb RL2,#0x8
0a66ca  movb 0xcab7,RL2
0a66ce  movb RL3,0xd1ad
0a66d2  movb 0xcab8,RL3
0a66d6  movb RL4,0xc7cd
0a66da  movb 0xcab9,RL4
0a66de  movb RL5,#0x0
0a66e0  bmov r5.0x0,0xfd5c.0x8
0a66e4  movb 0xcaba,RL5
0a66e8  LAB_0a66e8: jnb 0xfd6e.0x9,0x0a672a
0a66ec  movb RL1,#0x4
0a66ee  mov r2,#0x0
0a66f0  bmov r2.0x0,0xfd5c.0xc
0a66f4  shl r2,#0x5
0a66f6  mov r3,#0x0
0a66f8  bmov r3.0x0,0xfd4e.0x2
0a66fc  shl r3,#0x6
0a66fe  orb RL2,RL3
0a6700  mov r3,#0x0
0a6702  bmov r3.0x0,0xfdbe.0x2
0a6706  shl r3,#0x7
0a6708  orb RL2,RL3
0a670a  orb RL2,#0xb
0a670e  movb 0xcab7,RL2
0a6712  movb RL3,0xc1e6
0a6716  movb 0xcab8,RL3
0a671a  movb RL4,0xcb85
0a671e  movb 0xcab9,RL4
0a6722  movb RL5,0xe537
0a6726  movb 0xcaba,RL5
0a672a  LAB_0a672a: jnb 0xfd6e.0x8,0x0a676c
0a672e  movb RL1,#0x4
0a6730  mov r2,#0x0
0a6732  bmov r2.0x0,0xfd5c.0xb
0a6736  shl r2,#0x5
0a6738  mov r3,#0x0
0a673a  bmov r3.0x0,0xfd4e.0x2
0a673e  shl r3,#0x6
0a6740  orb RL2,RL3
0a6742  mov r3,#0x0
0a6744  bmov r3.0x0,0xfdbe.0x2
0a6748  shl r3,#0x7
0a674a  orb RL2,RL3
0a674c  orb RL2,#0xc
0a6750  movb 0xcab7,RL2
0a6754  movb RL3,0xc1e6
0a6758  movb 0xcab8,RL3
0a675c  movb RL4,0xcb82
0a6760  movb 0xcab9,RL4
0a6764  movb RL5,0xe533
0a6768  movb 0xcaba,RL5
0a676c  LAB_0a676c: jnb 0xfd70.0x4,0x0a679a
0a6770  movb RL1,#0x4
0a6772  mov r2,#0x0
0a6774  bmov r2.0x0,0xfd5c.0x6
0a6778  shl r2,#0x5
0a677a  orb RL2,#0xd
0a677e  movb 0xcab7,RL2
0a6782  movb RL3,0xc1e6
0a6786  movb 0xcab8,RL3
0a678a  movb RL4,0xe5d1
0a678e  movb 0xcab9,RL4
0a6792  movb RL5,0xe5d3
0a6796  movb 0xcaba,RL5
0a679a  LAB_0a679a: jnb 0xfd70.0x5,0x0a67d4
0a679e  movb RL1,#0x4
0a67a0  mov r2,#0x0
0a67a2  bmov r2.0x0,0xfd6c.0x0
0a67a6  shl r2,#0x5
0a67a8  movb RL3,0xcb96
0a67ac  andb RL3,#0x3
0a67ae  movbz r3,RL3
0a67b0  shl r3,#0x6
0a67b2  orb RL2,RL3
0a67b4  orb RL2,#0xe
0a67b8  movb 0xcab7,RL2
0a67bc  movb RL3,0xcac6
0a67c0  movb 0xcab8,RL3
0a67c4  movb RL4,0xe5d7
0a67c8  movb 0xcab9,RL4
0a67cc  movb RL5,0xc1f1
0a67d0  movb 0xcaba,RL5
0a67d4  LAB_0a67d4: jnb 0xfd36.0x9,0x0a67f8
0a67d8  movb RL1,#0x4
0a67da  movb RL2,#0xf
0a67dc  movb 0xcab7,RL2
0a67e0  movb RL3,0xc798
0a67e4  movb 0xcab8,RL3
0a67e8  movb RL4,0xc799
0a67ec  movb 0xcab9,RL4
0a67f0  movb RL5,0xcd3a
0a67f4  movb 0xcaba,RL5
0a67f8  LAB_0a67f8: jnb 0xfd28.0xf,0x0a681c
0a67fc  movb RL1,#0x1
0a67fe  movb RL2,#0x9
0a6800  movb 0xcab7,RL2
0a6804  movb RL3,0xe5f1
0a6808  movb 0xcab8,RL3
0a680c  movb RL4,0xcb6d
0a6810  movb 0xcab9,RL4
0a6814  movb RL5,0xc1eb
0a6818  movb 0xcaba,RL5
0a681c  LAB_0a681c: jnb 0xfd22.0x6,0x0a6842
0a6820  movb RL1,#0x2
0a6822  movb RL2,#0xa
0a6824  movb 0xcab7,RL2
0a6828  movb RL3,0xc1e6
0a682c  movb 0xcab8,RL3
0a6830  mov r12,0xfdde
0a6834  and r12,#0x3f
0a6838  mov r4,r12
0a683a  movb 0xcab9,RL4
0a683e  movb 0xcaba,0xff1c
0a6842  LAB_0a6842: mov [-r0],r1
0a6844  mov r12,#0x45
0a6848  mov r1,[r0+]
0a684a  movbz r13,RL1
0a684c  calls 0x0b6f98
0a6850  bmov 0xfda6.0x5,0xfd9c.0x1
0a6854  rets
*/
