// obd_m06_can_fmt @ 0c0312  (772 bytes)

/* OBD-II CAN Mode $06 9-byte test-result formatter (MID, TID, UASID, val16, min16, max16; calls
   readiness cb via 0df536 & scales via 0bd840) */

void obd_m06_can_fmt(undefined1 param_1,ushort param_2,ushort param_3,ushort param_4,
                    undefined2 unaff_00000000,undefined2 unaff_00000002,short unaff_00000004,
                    short unaff_00000006,undefined1 unaff_00000008,char unaff_0000000e)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 local_a;
  undefined1 local_9;
  
  if (param_4 < 9) {
    *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  }
  else {
    cVar2 = DAT_00e1b6;
    if (cVar2 == '\0') {
      uVar5 = param_2 + 1;
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x46;
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 1;
      DAT_00e1b6 = 1;
      DAT_00e1b5 = 1;
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 10;
    }
    else {
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 9;
      uVar5 = param_2;
    }
    *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) = param_1;
    *(undefined1 *)((uint3)(uVar5 + 1 & 0x3fff) + 0xf0000) = (undefined1)unaff_00000000;
    uVar4 = uVar5 + 3;
    *(undefined1 *)((uint3)(uVar5 + 2 & 0x3fff) + 0xf0000) = unaff_00000000._1_1_;
    cVar2 = sys_call_far_r4r5(param_4);
    if (cVar2 == '\0') {
      if (unaff_0000000e == '\x02') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_9 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_9;
        local_a = (undefined1)uVar1;
        *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0xf0000) = local_a;
        if (unaff_00000004 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000004,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          local_9 = (undefined1)((ushort)uVar1 >> 8);
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = local_9;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = local_a;
        }
        if (unaff_00000006 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0xff;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = 0xff;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000006,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          local_9 = (undefined1)((ushort)uVar1 >> 8);
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = local_9;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = local_a;
        }
      }
      else if (unaff_0000000e == '\0') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_a = (undefined1)uVar1;
        *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0xf0000) = local_a;
        if (unaff_00000004 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000004,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = local_a;
        }
        if (unaff_00000006 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0xff;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = 0xff;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000006,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = local_a;
        }
      }
      else if (unaff_0000000e == '\x03') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_9 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_9;
        local_a = (undefined1)uVar1;
        *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0xf0000) = local_a;
        if (unaff_00000004 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000004,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          local_9 = (undefined1)((ushort)uVar1 >> 8);
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = local_9;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = local_a;
        }
        if (unaff_00000006 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0xff;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = 0xff;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000006,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          local_9 = (undefined1)((ushort)uVar1 >> 8);
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = local_9;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = local_a;
        }
      }
      else if (unaff_0000000e == '\x01') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_a = (undefined1)uVar1;
        *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0xf0000) = local_a;
        if (unaff_00000004 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000004,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = local_a;
        }
        if (unaff_00000006 == 0) {
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0xff;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = 0xff;
        }
        else {
          uVar4 = obd_val_read_scale(unaff_00000006,unaff_00000008);
          uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0;
          local_a = (undefined1)uVar1;
          *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = local_a;
        }
      }
    }
    else {
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0xf0000) = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0c0312  mov [-r0],r15
0c0314  mov [-r0],r12
0c0316  mov [-r0],r9
0c0318  mov [-r0],r8
0c031a  sub r0,#0x2
0c031c  mov r8,r14
0c031e  mov r9,r13
0c0320  cmp r15,#0x9
0c0324  jmpa cc_C,0x0c0608
0c0328  movb RL4,0xe1b6
0c032c  cmpb RL4,#0x0
0c032e  jmpr cc_NE,0x0c034e
0c0330  movb RL5,#0x46
0c0334  mov r4,r9
0c0336  add r9,#0x1
0c0338  movb [r4],RL5
0c033a  movb RL4,#0x1
0c033c  movb [r8],RL4
0c033e  movb 0xe1b6,RL4
0c0342  movb RL3,#0x1
0c0344  movb 0xe1b5,RL3
0c0348  movb RL2,#0xa
0c034a  movb [r8],RL2
0c034c  jmpr cc_UC,0x0c0352
0c034e  LAB_0c034e: movb RL4,#0x9
0c0350  movb [r8],RL4
0c0352  LAB_0c0352: movb RL4,[r0+#0x6]
0c0356  mov r5,r9
0c0358  add r9,#0x1
0c035a  movb [r5],RL4
0c035c  movb RL4,[r0+#0xa]
0c0360  mov r5,r9
0c0362  add r9,#0x1
0c0364  movb [r5],RL4
0c0366  movb RL4,[r0+#0xb]
0c036a  mov r5,r9
0c036c  add r9,#0x1
0c036e  movb [r5],RL4
0c0370  mov r4,[r0+#0x14]
0c0374  mov r5,[r0+#0x16]
0c0378  calls 0x0df536
0c037c  cmpb RL4,#0x0
0c037e  jmpa cc_NE,0x0c05e0
0c0382  movb RL4,[r0+#0x18]
0c0386  cmpb RL4,#0x2
0c0388  jmpr cc_EQ,0x0c039e
0c038a  cmpb RL4,#0x0
0c038c  jmpr cc_EQ,0x0c0420
0c038e  cmpb RL4,#0x3
0c0390  jmpa cc_EQ,0x0c04ae
0c0394  cmpb RL4,#0x1
0c0396  jmpa cc_EQ,0x0c053e
0c039a  jmpa cc_UC,0x0c060c
0c039e  LAB_0c039e: mov r12,[r0+#0xc]
0c03a2  movb RL4,[r0+#0x12]
0c03a6  movbz r13,RL4
0c03a8  calls 0x0bd840
0c03ac  mov [r0],[r4]
0c03ae  movb RL4,[r0+#0x1]
0c03b2  mov r5,r9
0c03b4  add r9,#0x1
0c03b6  movb [r5],RL4
0c03b8  mov r4,r9
0c03ba  add r9,#0x1
0c03bc  movb [r4],[r0]
0c03be  mov r4,[r0+#0xe]
0c03c2  cmp r4,#0x0
0c03c4  jmpr cc_EQ,0x0c03e6
0c03c6  mov r12,r4
0c03c8  movb RL4,[r0+#0x12]
0c03cc  movbz r13,RL4
0c03ce  calls 0x0bd840
0c03d2  mov [r0],[r4]
0c03d4  movb RL4,[r0+#0x1]
0c03d8  mov r5,r9
0c03da  add r9,#0x1
0c03dc  movb [r5],RL4
0c03de  mov r4,r9
0c03e0  add r9,#0x1
0c03e2  movb [r4],[r0]
0c03e4  jmpr cc_UC,0x0c03f4
0c03e6  LAB_0c03e6: movb RL4,#0x0
0c03e8  mov r5,r9
0c03ea  add r9,#0x1
0c03ec  movb [r5],RL4
0c03ee  mov r5,r9
0c03f0  add r9,#0x1
0c03f2  movb [r5],RL4
0c03f4  LAB_0c03f4: mov r4,[r0+#0x10]
0c03f8  cmp r4,#0x0
0c03fa  jmpa cc_EQ,0x0c05ce
0c03fe  mov r12,r4
0c0400  movb RL4,[r0+#0x12]
0c0404  movbz r13,RL4
0c0406  calls 0x0bd840
0c040a  mov [r0],[r4]
0c040c  movb RL4,[r0+#0x1]
0c0410  mov r5,r9
0c0412  add r9,#0x1
0c0414  movb [r5],RL4
0c0416  mov r4,r9
0c0418  add r9,#0x1
0c041a  movb [r4],[r0]
0c041c  jmpa cc_UC,0x0c060c
0c0420  LAB_0c0420: mov r12,[r0+#0xc]
0c0424  movb RL4,[r0+#0x12]
0c0428  movbz r13,RL4
0c042a  calls 0x0bd840
0c042e  mov [r0],[r4]
0c0430  movb RL4,#0x0
0c0432  mov r5,r9
0c0434  add r9,#0x1
0c0436  movb [r5],RL4
0c0438  mov r4,r9
0c043a  add r9,#0x1
0c043c  movb [r4],[r0]
0c043e  mov r4,[r0+#0xe]
0c0442  cmp r4,#0x0
0c0444  jmpr cc_EQ,0x0c0464
0c0446  mov r12,r4
0c0448  movb RL4,[r0+#0x12]
0c044c  movbz r13,RL4
0c044e  calls 0x0bd840
0c0452  mov [r0],[r4]
0c0454  movb RL4,#0x0
0c0456  mov r5,r9
0c0458  add r9,#0x1
0c045a  movb [r5],RL4
0c045c  mov r4,r9
0c045e  add r9,#0x1
0c0460  movb [r4],[r0]
0c0462  jmpr cc_UC,0x0c0472
0c0464  LAB_0c0464: movb RL4,#0x0
0c0466  mov r5,r9
0c0468  add r9,#0x1
0c046a  movb [r5],RL4
0c046c  mov r5,r9
0c046e  add r9,#0x1
0c0470  movb [r5],RL4
0c0472  LAB_0c0472: mov r4,[r0+#0x10]
0c0476  cmp r4,#0x0
0c0478  jmpr cc_EQ,0x0c049a
0c047a  mov r12,r4
0c047c  movb RL4,[r0+#0x12]
0c0480  movbz r13,RL4
0c0482  calls 0x0bd840
0c0486  mov [r0],[r4]
0c0488  movb RL4,#0x0
0c048a  mov r5,r9
0c048c  add r9,#0x1
0c048e  movb [r5],RL4
0c0490  mov r4,r9
0c0492  add r9,#0x1
0c0494  movb [r4],[r0]
0c0496  jmpa cc_UC,0x0c060c
0c049a  LAB_0c049a: movb RL4,#0xff
0c049e  mov r5,r9
0c04a0  add r9,#0x1
0c04a2  movb [r5],RL4
0c04a4  mov r5,r9
0c04a6  add r9,#0x1
0c04a8  movb [r5],RL4
0c04aa  jmpa cc_UC,0x0c060c
0c04ae  LAB_0c04ae: mov r12,[r0+#0xc]
0c04b2  movb RL4,[r0+#0x12]
0c04b6  movbz r13,RL4
0c04b8  calls 0x0bd840
0c04bc  mov [r0],[r4]
0c04be  movb RL4,[r0+#0x1]
0c04c2  mov r5,r9
0c04c4  add r9,#0x1
0c04c6  movb [r5],RL4
0c04c8  mov r4,r9
0c04ca  add r9,#0x1
0c04cc  movb [r4],[r0]
0c04ce  mov r4,[r0+#0xe]
0c04d2  cmp r4,#0x0
0c04d4  jmpr cc_EQ,0x0c04f6
0c04d6  mov r12,r4
0c04d8  movb RL4,[r0+#0x12]
0c04dc  movbz r13,RL4
0c04de  calls 0x0bd840
0c04e2  mov [r0],[r4]
0c04e4  movb RL4,[r0+#0x1]
0c04e8  mov r5,r9
0c04ea  add r9,#0x1
0c04ec  movb [r5],RL4
0c04ee  mov r4,r9
0c04f0  add r9,#0x1
0c04f2  movb [r4],[r0]
0c04f4  jmpr cc_UC,0x0c0504
0c04f6  LAB_0c04f6: movb RL4,#0x0
0c04f8  mov r5,r9
0c04fa  add r9,#0x1
0c04fc  movb [r5],RL4
0c04fe  mov r5,r9
0c0500  add r9,#0x1
0c0502  movb [r5],RL4
0c0504  LAB_0c0504: mov r4,[r0+#0x10]
0c0508  cmp r4,#0x0
0c050a  jmpr cc_EQ,0x0c052c
0c050c  mov r12,r4
0c050e  movb RL4,[r0+#0x12]
0c0512  movbz r13,RL4
0c0514  calls 0x0bd840
0c0518  mov [r0],[r4]
0c051a  movb RL4,[r0+#0x1]
0c051e  mov r5,r9
0c0520  add r9,#0x1
0c0522  movb [r5],RL4
0c0524  mov r4,r9
0c0526  add r9,#0x1
0c0528  movb [r4],[r0]
0c052a  jmpr cc_UC,0x0c060c
0c052c  LAB_0c052c: movb RL4,#0xff
0c0530  mov r5,r9
0c0532  add r9,#0x1
0c0534  movb [r5],RL4
0c0536  mov r5,r9
0c0538  add r9,#0x1
0c053a  movb [r5],RL4
0c053c  jmpr cc_UC,0x0c060c
0c053e  LAB_0c053e: mov r12,[r0+#0xc]
0c0542  movb RL4,[r0+#0x12]
0c0546  movbz r13,RL4
0c0548  calls 0x0bd840
0c054c  mov [r0],[r4]
0c054e  movb RL4,#0x0
0c0550  mov r5,r9
0c0552  add r9,#0x1
0c0554  movb [r5],RL4
0c0556  movb RL4,[r0]
0c0558  mov r5,r9
0c055a  add r9,#0x1
0c055c  movb [r5],RL4
0c055e  mov r4,[r0+#0xe]
0c0562  cmp r4,#0x0
0c0564  jmpr cc_EQ,0x0c0586
0c0566  mov r12,r4
0c0568  movb RL4,[r0+#0x12]
0c056c  movbz r13,RL4
0c056e  calls 0x0bd840
0c0572  mov [r0],[r4]
0c0574  movb RL4,#0x0
0c0576  mov r5,r9
0c0578  add r9,#0x1
0c057a  movb [r5],RL4
0c057c  movb RL4,[r0]
0c057e  mov r5,r9
0c0580  add r9,#0x1
0c0582  movb [r5],RL4
0c0584  jmpr cc_UC,0x0c0594
0c0586  LAB_0c0586: movb RL4,#0x0
0c0588  mov r5,r9
0c058a  add r9,#0x1
0c058c  movb [r5],RL4
0c058e  mov r5,r9
0c0590  add r9,#0x1
0c0592  movb [r5],RL4
0c0594  LAB_0c0594: mov r4,[r0+#0x10]
0c0598  cmp r4,#0x0
0c059a  jmpr cc_EQ,0x0c05bc
0c059c  mov r12,r4
0c059e  movb RL4,[r0+#0x12]
0c05a2  movbz r13,RL4
0c05a4  calls 0x0bd840
0c05a8  mov [r0],[r4]
0c05aa  movb RL4,#0x0
0c05ac  mov r5,r9
0c05ae  add r9,#0x1
0c05b0  movb [r5],RL4
0c05b2  movb RL4,[r0]
0c05b4  mov r5,r9
0c05b6  add r9,#0x1
0c05b8  movb [r5],RL4
0c05ba  jmpr cc_UC,0x0c060c
0c05bc  LAB_0c05bc: movb RL4,#0xff
0c05c0  mov r5,r9
0c05c2  add r9,#0x1
0c05c4  movb [r5],RL4
0c05c6  mov r5,r9
0c05c8  add r9,#0x1
0c05ca  movb [r5],RL4
0c05cc  jmpr cc_UC,0x0c060c
0c05ce  LAB_0c05ce: movb RL4,#0xff
0c05d2  mov r5,r9
0c05d4  add r9,#0x1
0c05d6  movb [r5],RL4
0c05d8  mov r5,r9
0c05da  add r9,#0x1
0c05dc  movb [r5],RL4
0c05de  jmpr cc_UC,0x0c060c
0c05e0  LAB_0c05e0: movb RL4,#0x0
0c05e2  mov r5,r9
0c05e4  add r9,#0x1
0c05e6  movb [r5],RL4
0c05e8  mov r5,r9
0c05ea  add r9,#0x1
0c05ec  movb [r5],RL4
0c05ee  mov r5,r9
0c05f0  add r9,#0x1
0c05f2  movb [r5],RL4
0c05f4  mov r5,r9
0c05f6  add r9,#0x1
0c05f8  movb [r5],RL4
0c05fa  mov r5,r9
0c05fc  add r9,#0x1
0c05fe  movb [r5],RL4
0c0600  mov r5,r9
0c0602  add r9,#0x1
0c0604  movb [r5],RL4
0c0606  jmpr cc_UC,0x0c060c
0c0608  LAB_0c0608: movb RL4,#0x0
0c060a  movb [r8],RL4
0c060c  LAB_0c060c: add r0,#0x2
0c060e  mov r8,[r0+]
0c0610  mov r9,[r0+]
0c0612  add r0,#0x4
0c0614  rets
*/
