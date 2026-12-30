// obd_fault_report_imm @ 0ae4fc  (300 bytes)

/* Immediate (non-debounced) OBD fault reporter (22+ callers; S75 counterpart 0b6f98): updates
   status word via 0x92316[id], sets active/tested bits directly, calls 0b050c, returns active bit
   in PSW.C */

ushort obd_fault_report_imm(short param_1,ushort param_2,undefined2 param_3)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar1 = param_1 * 10 + 0x631c;
  v_obd_cur_status =
       *(undefined2 *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
  uVar2 = v_ign_flags_a;
  if ((uVar2 & 4) == 0) {
    if ((param_2 & 0x10) == 0) {
      uVar2 = v_obd_cur_status;
      v_obd_cur_status = uVar2 & 0xffef;
    }
    else {
      uVar2 = v_obd_cur_status;
      if ((((uVar2 & 0x10) == 0) && (uVar2 = v_obd_cur_status, (uVar2 & 0x80) != 0)) &&
         (uVar2 = v_obd_cur_status, (uVar2 & 0x400) == 0)) {
        obd_hook_stub_0b159a(param_1,param_3);
        uVar2 = v_obd_cur_status;
        v_obd_cur_status = uVar2 | 0x400;
      }
      uVar2 = v_obd_cur_status;
      v_obd_cur_status = uVar2 | 0x10;
      uVar2 = v_obd_cur_status;
      v_obd_cur_status = uVar2 & 0xfff0 | param_2 & 0xf;
    }
    DAT_00f687 = 0;
    if (((param_2 & 0x20) != 0) && (uVar2 = v_obd_cur_status, (uVar2 & 0x20) == 0)) {
      uVar2 = v_obd_cur_status;
      v_obd_cur_status = uVar2 | 0x20;
      uVar2 = v_obd_cur_status;
      if ((uVar2 & 0x100) != 0) {
        uVar2 = v_obd_cur_status;
        if ((uVar2 & 0x80) == 0) {
          DAT_00f687 = 2;
        }
        else {
          DAT_00f687 = 1;
        }
      }
    }
    if ((param_2 & 0x40) == 0) {
      if ((param_2 & 0x80) != 0) {
        uVar2 = v_obd_cur_status;
        v_obd_cur_status = uVar2 & 0xfeff;
      }
    }
    else {
      uVar2 = v_obd_cur_status;
      if ((uVar2 & 0x100) == 0) {
        DAT_00f687 = 2;
        uVar2 = v_obd_cur_status;
        v_obd_cur_status = uVar2 | 0x100;
      }
    }
    uVar3 = v_obd_cur_status;
    *(undefined2 *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
         uVar3;
    uVar4 = DAT_00f687;
    obd_fault_slot_dispatch(param_1,uVar4);
  }
  else {
    uVar1 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfff0 | param_2 & 0xf;
  }
  uVar1 = v_obd_cur_status;
  uVar3 = PSW;
  uVar2 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  return uVar1 >> 8 & 1;
}


/* ---- disassembly ----
0ae4fc  mov [-r0],r14
0ae4fe  mov [-r0],r9
0ae500  mov [-r0],r8
0ae502  mov [-r0],r6
0ae504  mov r8,r12
0ae506  mov r9,r13
0ae508  mov r6,#0x631c
0ae50c  mov r4,r8
0ae50e  shl r4,#0x2
0ae510  add r4,r8
0ae512  shl r4,#0x1
0ae514  add r6,r4
0ae516  mov r4,[r6]
0ae518  mov 0xf680,[r4]
0ae51c  jnb 0xfd38.0x2,0x0ae538
0ae520  mov r4,#0xf
0ae522  and r4,r9
0ae524  mov r5,[r6]
0ae526  and r4,#0xf
0ae52a  mov r2,[r5]
0ae52c  and r2,#0xfff0
0ae530  or r2,r4
0ae532  mov [r5],r2
0ae534  jmpa cc_UC,0x0ae610
0ae538  LAB_0ae538: mov r4,#0x10
0ae53c  and r4,r9
0ae53e  cmp r4,#0x0
0ae540  jmpr cc_EQ,0x0ae588
0ae542  mov r4,0xf680
0ae546  jb r4.0x4,0x0ae568
0ae54a  mov r5,0xf680
0ae54e  jnb r5.0x7,0x0ae568
0ae552  mov r2,0xf680
0ae556  jb r2.0xa,0x0ae568
0ae55a  mov r12,r8
0ae55c  calls 0x0b159a
0ae560  mov r4,#0x400
0ae564  or 0xf680,r4
0ae568  LAB_0ae568: mov r4,#0x10
0ae56c  or 0xf680,r4
0ae570  mov r4,#0xf
0ae572  and r4,r9
0ae574  and r4,#0xf
0ae578  mov r5,0xf680
0ae57c  and r5,#0xfff0
0ae580  or r5,r4
0ae582  mov 0xf680,r5
0ae586  jmpr cc_UC,0x0ae590
0ae588  LAB_0ae588: mov r4,#0xffef
0ae58c  and 0xf680,r4
0ae590  LAB_0ae590: movb 0xf687,0xff1c
0ae594  mov r4,#0x20
0ae598  and r4,r9
0ae59a  cmp r4,#0x0
0ae59c  jmpr cc_EQ,0x0ae5cc
0ae59e  mov r4,0xf680
0ae5a2  jb r4.0x5,0x0ae5cc
0ae5a6  mov r5,#0x20
0ae5aa  or 0xf680,r5
0ae5ae  mov r4,0xf680
0ae5b2  jnb r4.0x8,0x0ae5cc
0ae5b6  mov r2,0xf680
0ae5ba  jb r2.0x7,0x0ae5c6
0ae5be  movb RL4,#0x2
0ae5c0  movb 0xf687,RL4
0ae5c4  jmpr cc_UC,0x0ae5cc
0ae5c6  LAB_0ae5c6: movb RL4,#0x1
0ae5c8  movb 0xf687,RL4
0ae5cc  LAB_0ae5cc: mov r4,#0x40
0ae5d0  and r4,r9
0ae5d2  cmp r4,#0x0
0ae5d4  jmpr cc_EQ,0x0ae5ee
0ae5d6  mov r4,0xf680
0ae5da  jb r4.0x8,0x0ae600
0ae5de  movb RL4,#0x2
0ae5e0  movb 0xf687,RL4
0ae5e4  mov r4,#0x100
0ae5e8  or 0xf680,r4
0ae5ec  jmpr cc_UC,0x0ae600
0ae5ee  LAB_0ae5ee: mov r4,#0x80
0ae5f2  and r4,r9
0ae5f4  cmp r4,#0x0
0ae5f6  jmpr cc_EQ,0x0ae600
0ae5f8  mov r4,#0xfeff
0ae5fc  and 0xf680,r4
0ae600  LAB_0ae600: mov r4,[r6]
0ae602  mov [r4],0xf680
0ae606  mov r12,r8
0ae608  movbz r13,0xf687
0ae60c  calls 0x0b050c
0ae610  LAB_0ae610: mov r4,0xf680
0ae614  shr r4,#0x8
0ae616  and r4,#0x1
0ae618  cmp r4,#0x0
0ae61a  bmovn 0xff10.0x6,0xff10.0x3
0ae61e  mov r6,[r0+]
0ae620  mov r8,[r0+]
0ae622  mov r9,[r0+]
0ae624  add r0,#0x2
0ae626  rets
*/
