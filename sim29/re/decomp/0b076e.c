// obd_simcond_confirm_dtc @ 0b076e  (270 bytes)

/* Called by obd_simcond_eval: promotes similar-conditions-matched fault slot toward MIL maturation
   (+8 vs 0xF0CCF) and checks misfire merge 0b12bc */

void obd_simcond_confirm_dtc(short param_1)

{
  ushort uVar1;
  byte bVar2;
  short sVar3;
  byte bVar4;
  ushort uVar5;
  ushort local_c;
  
  if (((*(ushort *)
         ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) & 0x80)
       != 0) && (bVar4 = obd_slot_find_by_id(param_1), bVar4 < 10)) {
    sVar3 = (ushort)bVar4 * 10;
    bVar4 = *(byte *)((uint3)(sVar3 + 0xc3f2U & 0x3fff) + 0xf0000);
    bVar2 = *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(param_1 * 10 +
                                                                                    0x631aU & 0x3fff
                                                                                   ) + 0xf0000) +
                                                                 0x10U & 0x3fff) + 0xf0000) & 0xf0)
                                      >> 4) << 2) + 0xf0ccf);
    uVar1 = *(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000);
    local_c = uVar1 & 0xfeff;
    if ((uVar1 & 0x80) == 0) {
      obd_misf_slot_merge(param_1);
      uVar5 = PSW;
      if ((uVar5 & 0x40) == 0) {
        uVar5 = (ushort)bVar4 +
                (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(
                                                  ushort)(param_1 * 10) + 0x9231a) + 0x10U & 0x3fff)
                                                  + 0xf0000) & 0xf0) >> 4) << 2) + 0xf0cce);
        if (bVar2 <= uVar5) {
          local_c = uVar1 & 0xf87f | 0x280;
          uVar5 = (ushort)bVar2;
        }
      }
      else {
        uVar5 = (ushort)bVar2;
        local_c = uVar1 & 0xf87f | 0x280;
      }
    }
    else {
      uVar5 = (ushort)bVar2;
    }
    *(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000) = local_c;
    *(char *)((uint3)(sVar3 + 0xc3f2U & 0x3fff) + 0xf0000) = (char)uVar5;
  }
  return;
}


/* ---- disassembly ----
0b076e  mov [-r0],r12
0b0770  mov [-r0],r9
0b0772  mov [-r0],r8
0b0774  mov [-r0],r7
0b0776  mov [-r0],r6
0b0778  sub r0,#0x2
0b077a  mov r4,r12
0b077c  shl r4,#0x2
0b077e  add r4,r12
0b0780  shl r4,#0x1
0b0782  mov r5,[r4+#0x631c]
0b0786  mov r4,[r5]
0b0788  jnb r4.0x7,0x0b086e
0b078c  mov r12,[r0+#0xa]
0b0790  calls 0x0b04e2
0b0794  movb RL7,RL4
0b0796  cmpb RL7,#0xa
0b079a  jmpr cc_NC,0x0b086e
0b079c  mov r8,#0xc3ea
0b07a0  movbz r4,RL7
0b07a2  mov r5,r4
0b07a4  shl r5,#0x2
0b07a6  add r5,r4
0b07a8  shl r5,#0x1
0b07aa  add r8,r5
0b07ac  mov r4,r8
0b07ae  add r4,#0x8
0b07b2  movb RL5,[r4]
0b07b4  movbz r9,RL5
0b07b6  mov r4,#0x631a
0b07ba  mov r5,[r0+#0xa]
0b07be  mov r2,r5
0b07c0  shl r2,#0x2
0b07c2  add r2,r5
0b07c4  shl r2,#0x1
0b07c6  add r4,r2
0b07c8  mov r2,[r4]
0b07ca  movb RL4,[r2+#0x10]
0b07ce  movbz r4,RL4
0b07d0  and r4,#0xf0
0b07d4  ashr r4,#0x4
0b07d6  shl r4,#0x2
0b07d8  movb RL6,[r4+#0xccf]
0b07dc  mov r4,r8
0b07de  add r4,#0x4
0b07e0  mov [r0],[r4]
0b07e2  mov r2,[r0]
0b07e4  and r2,#0xfeff
0b07e8  mov [r0],r2
0b07ea  mov r4,[r0]
0b07ec  jnb r4.0x7,0x0b07f4
0b07f0  movbz r9,RL6
0b07f2  jmpr cc_UC,0x0b0862
0b07f4  LAB_0b07f4: mov r12,[r0+#0xa]
0b07f8  calls 0x0b12bc
0b07fc  jnb 0xff10.0x6,0x0b081c
0b0800  movbz r9,RL6
0b0802  mov r4,[r0]
0b0804  bfldl r4,#0x80,#0x80
0b0808  mov [r0],r4
0b080a  mov r5,[r0]
0b080c  bfldh r5,#0x2,#0x2
0b0810  mov [r0],r5
0b0812  mov r4,[r0]
0b0814  and r4,#0xfbff
0b0818  mov [r0],r4
0b081a  jmpr cc_UC,0x0b0862
0b081c  LAB_0b081c: mov r4,[r0+#0xa]
0b0820  mov r5,r4
0b0822  shl r5,#0x2
0b0824  add r5,r4
0b0826  shl r5,#0x1
0b0828  mov r2,[r5+#0x631a]
0b082c  movb RL4,[r2+#0x10]
0b0830  movbz r4,RL4
0b0832  and r4,#0xf0
0b0836  ashr r4,#0x4
0b0838  shl r4,#0x2
0b083a  movb RL5,[r4+#0xcce]
0b083e  movbz r4,RL5
0b0840  add r9,r4
0b0842  movbz r1,RL6
0b0844  cmp r9,r1
0b0846  jmpr cc_C,0x0b0862
0b0848  mov r9,r1
0b084a  mov r4,[r0]
0b084c  bfldl r4,#0x80,#0x80
0b0850  mov [r0],r4
0b0852  mov r5,[r0]
0b0854  bfldh r5,#0x2,#0x2
0b0858  mov [r0],r5
0b085a  mov r4,[r0]
0b085c  and r4,#0xfbff
0b0860  mov [r0],r4
0b0862  LAB_0b0862: mov r4,r8
0b0864  add r4,#0x4
0b0866  mov [r4],[r0]
0b0868  mov r4,r9
0b086a  movb [r8+#0x8],RL4
0b086e  LAB_0b086e: add r0,#0x2
0b0870  mov r6,[r0+]
0b0872  mov r7,[r0+]
0b0874  mov r8,[r0+]
0b0876  mov r9,[r0+]
0b0878  add r0,#0x2
0b087a  rets
*/
