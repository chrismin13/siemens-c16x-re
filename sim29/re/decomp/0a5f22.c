// can_rx_433_bcm_ac @ 0a5f22  (232 bytes)

/* CAN1 RX 0x433 (api[1]): unpacks BCM/climate 10-bit ambient/evap value 0xC960,
   A/C/blower/rear-defog/clutch flags into 0xC948/0xC94A/0xC946 (.8, .14) */

void can_rx_433_bcm_ac(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  undefined1 uVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  
  uVar1 = v_sys_cfg_flags;
  if ((uVar1 & 0x400) == 0) {
    bVar3 = DAT_00c939;
    bVar5 = DAT_00c93a;
    DAT_00c960 = (bVar3 & 3) << 8 | (ushort)bVar5;
    uVar4 = DAT_00c939;
    uVar8 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    uVar1 = ((uVar1 & 0x40) >> 6) << 0xc;
    uVar6 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar6 & 0xefff | uVar1;
    uVar4 = DAT_00c93b;
    uVar8 = PSW;
    uVar2 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar2 = v_can_rx_flags_c;
    v_can_rx_flags_c = uVar2 & 0xffdf | ((uVar7 & 0x40) >> 6) << 5;
    uVar4 = DAT_00c93b;
    uVar8 = PSW;
    uVar2 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar2 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar2 & 0xfeff | ((uVar7 & 0x40) >> 6) << 8;
    uVar4 = DAT_00c93b;
    uVar8 = PSW;
    uVar2 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    uVar2 = ((uVar2 & 0x40) >> 6) << 0xb;
    v_can_rx_flags_b = uVar6 & 0xe7ff | uVar1 | uVar2;
    uVar7 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar6 & 0xe7ef | uVar1 | uVar2 | (uVar7 >> 0xb & 1) << 4;
    uVar4 = DAT_00c93b;
    uVar8 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    uVar1 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar1 & 0xbfff | ((uVar2 & 0x40) >> 6) << 0xe;
  }
  return;
}


/* ---- disassembly ----
0a5f22  mov [-r0],r9
0a5f24  jb 0xfdf4.0xa,0x0a6006
0a5f28  movbz r4,0xc939
0a5f2c  and r4,#0x3
0a5f2e  shl r4,#0x8
0a5f30  movbz r5,0xc93a
0a5f34  or r4,r5
0a5f36  mov 0xc960,r4
0a5f3a  movbz r5,0xc939
0a5f3e  and r5,#0x4
0a5f40  cmp r5,#0x0
0a5f42  bmovn 0xff10.0x6,0xff10.0x3
0a5f46  mov r5,#0x0
0a5f48  bmov r5.0x0,0xff10.0x6
0a5f4c  and r5,#0x1
0a5f4e  shl r5,#0xc
0a5f50  mov r2,0xc948
0a5f54  and r2,#0xefff
0a5f58  or r2,r5
0a5f5a  mov 0xc948,r2
0a5f5e  movbz r5,0xc93b
0a5f62  and r5,#0x1
0a5f64  cmp r5,#0x0
0a5f66  bmovn 0xff10.0x6,0xff10.0x3
0a5f6a  mov r5,#0x0
0a5f6c  bmov r5.0x0,0xff10.0x6
0a5f70  and r5,#0x1
0a5f72  shl r5,#0x5
0a5f74  mov r3,0xc94a
0a5f78  and r3,#0xffdf
0a5f7c  or r3,r5
0a5f7e  mov 0xc94a,r3
0a5f82  movbz r5,0xc93b
0a5f86  and r5,#0x2
0a5f88  cmp r5,#0x0
0a5f8a  bmovn 0xff10.0x6,0xff10.0x3
0a5f8e  mov r5,#0x0
0a5f90  bmov r5.0x0,0xff10.0x6
0a5f94  and r5,#0x1
0a5f96  shl r5,#0x8
0a5f98  mov r1,0xc946
0a5f9c  and r1,#0xfeff
0a5fa0  or r1,r5
0a5fa2  mov 0xc946,r1
0a5fa6  movbz r5,0xc93b
0a5faa  and r5,#0x4
0a5fac  cmp r5,#0x0
0a5fae  bmovn 0xff10.0x6,0xff10.0x3
0a5fb2  mov r5,#0x0
0a5fb4  bmov r5.0x0,0xff10.0x6
0a5fb8  and r5,#0x1
0a5fba  shl r5,#0xb
0a5fbc  and r2,#0xf7ff
0a5fc0  or r2,r5
0a5fc2  mov 0xc948,r2
0a5fc6  mov r5,0xc948
0a5fca  shr r5,#0xb
0a5fcc  and r5,#0x1
0a5fce  and r5,#0x1
0a5fd0  shl r5,#0x4
0a5fd2  and r2,#0xffef
0a5fd6  or r2,r5
0a5fd8  mov 0xc948,r2
0a5fdc  movbz r5,0xc93b
0a5fe0  and r5,#0x8
0a5fe4  cmp r5,#0x0
0a5fe6  bmovn 0xff10.0x6,0xff10.0x3
0a5fea  bmov r9.0x0,0xff10.0x6
0a5fee  mov r5,#0x0
0a5ff0  bmov r5.0x0,r9.0x0
0a5ff4  and r5,#0x1
0a5ff6  shl r5,#0xe
0a5ff8  mov r2,0xc946
0a5ffc  and r2,#0xbfff
0a6000  or r2,r5
0a6002  mov 0xc946,r2
0a6006  LAB_0a6006: mov r9,[r0+]
0a6008  rets
*/
