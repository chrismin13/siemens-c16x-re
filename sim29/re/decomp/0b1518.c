// obd_simcond_fuel_eval @ 0b1518  (110 bytes)

/* Called by fuel trim diag 0ce3d8: when 0xF225A!=0, updates similar-conditions envelope & evaluates
   fuel-trim DTC 0x72 via 0b18d4/0b1992/0b1c22 */

void obd_simcond_fuel_eval(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  
  if (c_obd_simcond_en != '\0') {
    uVar1 = v_obd_calc_load;
    v_obd_calc_load_prev = uVar1;
    bVar4 = (*(ushort *)((uint3)((ushort)PTR_DAT_092790 & 0x3fff) + 0xf0000) & 0x10) != 0;
    if ((*(ushort *)((uint3)((ushort)PTR_DAT_092790 & 0x3fff) + 0xf0000) & 0x100) != 0) {
      bVar4 = bVar4 | 2;
    }
    bVar2 = DAT_00c7d3;
    if ((bVar2 & 1) != 0) {
      bVar4 = bVar4 | 4;
    }
    obd_simcond_env_update(0,bVar4);
    uVar3 = v_mon_flags_fd5c;
    if ((uVar3 & 0x400) != 0) {
      obd_simcond_eval(0x72,0xc7cc,0,
                       *(ushort *)((uint3)((ushort)PTR_DAT_092790 & 0x3fff) + 0xf0000) >> 8 & 1,0);
      obd_simcond_bucket_clr(0);
    }
  }
  return;
}


/* ---- disassembly ----
0b1518  mov [-r0],r9
0b151a  movb RL4,0x225a
0b151e  cmpb RL4,#0x0
0b1520  jmpr cc_EQ,0x0b1582
0b1522  movb RL5,0xc3d6
0b1526  movb 0xc3d7,RL5
0b152a  mov r9,#0x0
0b152c  mov r4,0x6790
0b1530  mov r5,[r4]
0b1532  jnb r5.0x4,0x0b1538
0b1536  mov r9,#0x1
0b1538  LAB_0b1538: mov r4,0x6790
0b153c  mov r5,[r4]
0b153e  jnb r5.0x8,0x0b1544
0b1542  or r9,#0x2
0b1544  LAB_0b1544: movbz r4,0xc7d3
0b1548  and r4,#0x1
0b154a  cmp r4,#0x0
0b154c  jmpr cc_EQ,0x0b1550
0b154e  or r9,#0x4
0b1550  LAB_0b1550: mov r12,#0x0
0b1552  mov r13,r9
0b1554  calls 0x0b18d4
0b1558  jnb 0xfd5c.0xa,0x0b1582
0b155c  mov r4,#0x0
0b155e  mov [-r0],r4
0b1560  mov r12,#0x72
0b1564  mov r13,#0xc7cc
0b1568  mov r14,r4
0b156a  mov r4,0x6790
0b156e  mov r5,[r4]
0b1570  shr r5,#0x8
0b1572  and r5,#0x1
0b1574  mov r15,r5
0b1576  calls 0x0b1992
0b157a  add r0,#0x2
0b157c  mov r12,#0x0
0b157e  calls 0x0b1c22
0b1582  LAB_0b1582: mov r9,[r0+]
0b1584  rets
*/
