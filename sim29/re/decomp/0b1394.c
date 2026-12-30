// obd_pid03_04_calc_100ms @ 0b1394  (118 bytes)

/* 100 ms ctrl task (0x27): computes Mode $01 PID $04 Calculated Load Value 0xC3D6 (92846 * 92852 >>
   7) and PID $03 Fuel System Status 0xE248 (1=OL, 2=CL, 4=OL-drv, 8=OL-flt) */

void obd_pid03_04_calc_100ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar4 = v_rpm_u8;
  uVar3 = v_air_charge._1_1_;
  uVar3 = lib_map2d_u8_x8y8(0x6846,uVar4,uVar3);
  uVar2 = v_air_p_ambient;
  uVar4 = lib_map1d_u8_x16(0x6852,uVar2);
  uVar3 = lib_mul_u8_shr7_sat(uVar3,uVar4);
  v_obd_calc_load = uVar3;
  uVar1 = v_lam_bank1_struct;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00cf0a;
    if ((uVar1 & 0x20) == 0) {
      uVar1 = DAT_00cf0a;
      if ((uVar1 & 0x10) == 0) {
        v_obd_fuel_sys_stat = 1;
      }
      else {
        v_obd_fuel_sys_stat = 4;
      }
    }
    else {
      v_obd_fuel_sys_stat = 8;
    }
  }
  else {
    v_obd_fuel_sys_stat = 2;
  }
  return;
}


/* ---- disassembly ----
0b1394  mov [-r0],r7
0b1396  mov [-r0],r6
0b1398  mov r12,#0x6846
0b139c  movbz r13,0xe2c0
0b13a0  movbz r14,0xd047
0b13a4  calls 0x0978a6
0b13a8  movb RL6,RL4
0b13aa  mov r12,#0x6852
0b13ae  mov r13,0xd0d8
0b13b2  calls 0x098116
0b13b6  movb RL7,RL4
0b13b8  movbz r12,RL6
0b13ba  movbz r13,RL7
0b13bc  calls 0x098bdc
0b13c0  movb 0xc3d6,RL4
0b13c4  mov r4,0xce28
0b13c8  and r4,#0x1
0b13ca  cmp r4,#0x0
0b13cc  jmpr cc_EQ,0x0b13d6
0b13ce  movb RL4,#0x2
0b13d0  movb 0xe248,RL4
0b13d4  jmpr cc_UC,0x0b1404
0b13d6  LAB_0b13d6: mov r4,0xcf0a
0b13da  and r4,#0x20
0b13de  cmp r4,#0x0
0b13e0  jmpr cc_EQ,0x0b13ea
0b13e2  movb RL4,#0x8
0b13e4  movb 0xe248,RL4
0b13e8  jmpr cc_UC,0x0b1404
0b13ea  LAB_0b13ea: mov r4,0xcf0a
0b13ee  and r4,#0x10
0b13f2  cmp r4,#0x0
0b13f4  jmpr cc_EQ,0x0b13fe
0b13f6  movb RL4,#0x4
0b13f8  movb 0xe248,RL4
0b13fc  jmpr cc_UC,0x0b1404
0b13fe  LAB_0b13fe: movb RL4,#0x1
0b1400  movb 0xe248,RL4
0b1404  LAB_0b1404: mov r6,[r0+]
0b1406  mov r7,[r0+]
0b1408  rets
*/
