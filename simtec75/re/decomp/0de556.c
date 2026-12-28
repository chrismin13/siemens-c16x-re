// nvm_store_imm @ 0de556  (728 bytes)

/* write the immobiliser pairing to adaptive +0x00..+0x8B, every value three times as (v, v+1, v+2):
   secrets 0xCCAD[16] (+0x00), 0xCC81[12] (+0x30), 0xCC8D[12] (+0x54), env id 0xCCEC (+0x78), 32-bit
   code 0xCCEE/0xCCF0 (+0x7E), 0xCCA2 (+0x8A), 0xCCA1 (+0x8B), each written through nvm_flash_write
   (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_imm(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  undefined1 local_16 [2];
  undefined1 local_14 [4];
  undefined1 local_10 [14];
  
  sVar4 = 0;
  do {
    iVar2 = (int)sVar4 * 3;
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base);
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 1;
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar2 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 2;
    nvm_flash_write((short)iVar2,(short)((uint)iVar2 >> 0x10),local_16,1);
    bVar1 = sVar4 < 0xf;
    sVar4 = sVar4 + 1;
  } while (bVar1);
  sVar4 = 0;
  do {
    iVar2 = (int)sVar4 * 3;
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi + (ushort)(0xffcf < v_nvm_blk_base),
                             v_nvm_blk_base + 0x30);
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 0x31;
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar2 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 0x32;
    nvm_flash_write((short)iVar2,(short)((uint)iVar2 >> 0x10),local_16,1);
    bVar1 = sVar4 < 0xb;
    sVar4 = sVar4 + 1;
  } while (bVar1);
  sVar4 = 0;
  do {
    iVar2 = (int)sVar4 * 3;
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi + (ushort)(0xffab < v_nvm_blk_base),
                             v_nvm_blk_base + 0x54);
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar3 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 0x55;
    nvm_flash_write((short)iVar3,(short)((uint)iVar3 >> 0x10),local_16,1);
    iVar2 = iVar2 + CONCAT22(v_nvm_blk_base_hi,v_nvm_blk_base) + 0x56;
    nvm_flash_write((short)iVar2,(short)((uint)iVar2 >> 0x10),local_16,1);
    bVar1 = sVar4 < 0xb;
    sVar4 = sVar4 + 1;
  } while (bVar1);
  nvm_flash_write(v_nvm_blk_base + 0x78,v_nvm_blk_base_hi + (ushort)(0xff87 < v_nvm_blk_base),
                  local_10,2);
  nvm_flash_write(v_nvm_blk_base + 0x7a,v_nvm_blk_base_hi + (ushort)(0xff85 < v_nvm_blk_base),
                  local_10,2);
  nvm_flash_write(v_nvm_blk_base + 0x7c,v_nvm_blk_base_hi + (ushort)(0xff83 < v_nvm_blk_base),
                  local_10,2);
  nvm_flash_write(v_nvm_blk_base + 0x7e,v_nvm_blk_base_hi + (ushort)(0xff81 < v_nvm_blk_base),
                  local_14,4);
  nvm_flash_write(v_nvm_blk_base + 0x82,v_nvm_blk_base_hi + (ushort)(0xff7d < v_nvm_blk_base),
                  local_14,4);
  nvm_flash_write(v_nvm_blk_base + 0x86,v_nvm_blk_base_hi + (ushort)(0xff79 < v_nvm_blk_base),
                  local_14,4);
  nvm_flash_write(v_nvm_blk_base + 0x8a,v_nvm_blk_base_hi + (ushort)(0xff75 < v_nvm_blk_base),0xcca2
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0x8b,v_nvm_blk_base_hi + (ushort)(0xff74 < v_nvm_blk_base),0xcca1
                  ,1);
  return;
}


/* ---- disassembly ----
0de556  mov [-r0],r8
0de558  sub r0,#0x14
0de55c  mov r8,#0x0
0de55e  LAB_0de55e: movb RL1,[r8+#0xccad]
0de562  movb [r0],RL1
0de564  mov r12,r8
0de566  mov r14,#0x3
0de568  mul r12,r14
0de56a  mov r13,0xfe0c
0de56e  mov r12,0xfe0e
0de572  mov [r0+#0xc],r12
0de576  mov [r0+#0xe],r13
0de57a  mov r15,r12
0de57c  mov r2,r13
0de57e  mov r12,0xe76e
0de582  mov r13,0xe770
0de586  add r12,r15
0de588  addc r13,r2
0de58a  mov r14,r0
0de58c  mov r15,#0x1
0de58e  calls 0x0dfa30
0de592  movb RL1,[r0]
0de594  addb RL1,#0x1
0de596  movb [r0],RL1
0de598  mov r12,[r0+#0xc]
0de59c  mov r13,[r0+#0xe]
0de5a0  mov r14,r12
0de5a2  mov r15,r13
0de5a4  mov r12,0xe76e
0de5a8  mov r13,0xe770
0de5ac  add r12,r14
0de5ae  addc r13,r15
0de5b0  add r12,#0x1
0de5b2  addc r13,#0x0
0de5b4  mov r14,r0
0de5b6  mov r15,#0x1
0de5b8  calls 0x0dfa30
0de5bc  movb RL1,[r0]
0de5be  addb RL1,#0x1
0de5c0  movb [r0],RL1
0de5c2  mov r12,[r0+#0xc]
0de5c6  mov r13,[r0+#0xe]
0de5ca  mov r14,r12
0de5cc  mov r15,r13
0de5ce  mov r12,0xe76e
0de5d2  mov r13,0xe770
0de5d6  add r12,r14
0de5d8  addc r13,r15
0de5da  add r12,#0x2
0de5dc  addc r13,#0x0
0de5de  mov r14,r0
0de5e0  mov r15,#0x1
0de5e2  calls 0x0dfa30
0de5e6  cmpi1 r8,#0xf
0de5e8  jmpr cc_SLT,0x0de55e
0de5ea  mov r8,#0x0
0de5ec  LAB_0de5ec: movb RL1,[r8+#0xcc81]
0de5f0  movb [r0],RL1
0de5f2  mov r12,0xe76e
0de5f6  mov r13,0xe770
0de5fa  add r12,#0x30
0de5fe  addc r13,#0x0
0de600  mov r14,r8
0de602  mov r2,#0x3
0de604  mul r14,r2
0de606  mov r15,0xfe0c
0de60a  mov r14,0xfe0e
0de60e  mov [r0+#0x10],r14
0de612  mov [r0+#0x12],r15
0de616  add r12,r14
0de618  addc r13,r15
0de61a  mov r14,r0
0de61c  mov r15,#0x1
0de61e  calls 0x0dfa30
0de622  movb RL1,[r0]
0de624  addb RL1,#0x1
0de626  movb [r0],RL1
0de628  mov r12,[r0+#0x10]
0de62c  mov r13,[r0+#0x12]
0de630  mov r14,r12
0de632  mov r15,r13
0de634  mov r12,0xe76e
0de638  mov r13,0xe770
0de63c  add r12,r14
0de63e  addc r13,r15
0de640  add r12,#0x31
0de644  addc r13,#0x0
0de646  mov r14,r0
0de648  mov r15,#0x1
0de64a  calls 0x0dfa30
0de64e  movb RL1,[r0]
0de650  addb RL1,#0x1
0de652  movb [r0],RL1
0de654  mov r12,[r0+#0x10]
0de658  mov r13,[r0+#0x12]
0de65c  mov r14,r12
0de65e  mov r15,r13
0de660  mov r12,0xe76e
0de664  mov r13,0xe770
0de668  add r12,r14
0de66a  addc r13,r15
0de66c  add r12,#0x32
0de670  addc r13,#0x0
0de672  mov r14,r0
0de674  mov r15,#0x1
0de676  calls 0x0dfa30
0de67a  cmpi1 r8,#0xb
0de67c  jmpr cc_SLT,0x0de5ec
0de67e  mov r8,#0x0
0de680  LAB_0de680: movb RL1,[r8+#0xcc8d]
0de684  movb [r0],RL1
0de686  mov r12,0xe76e
0de68a  mov r13,0xe770
0de68e  add r12,#0x54
0de692  addc r13,#0x0
0de694  mov r14,r8
0de696  mov r2,#0x3
0de698  mul r14,r2
0de69a  mov r15,0xfe0c
0de69e  mov r14,0xfe0e
0de6a2  mov [r0+#0x8],r14
0de6a6  mov [r0+#0xa],r15
0de6aa  add r12,r14
0de6ac  addc r13,r15
0de6ae  mov r14,r0
0de6b0  mov r15,#0x1
0de6b2  calls 0x0dfa30
0de6b6  movb RL1,[r0]
0de6b8  addb RL1,#0x1
0de6ba  movb [r0],RL1
0de6bc  mov r12,[r0+#0x8]
0de6c0  mov r13,[r0+#0xa]
0de6c4  mov r14,r12
0de6c6  mov r15,r13
0de6c8  mov r12,0xe76e
0de6cc  mov r13,0xe770
0de6d0  add r12,r14
0de6d2  addc r13,r15
0de6d4  add r12,#0x55
0de6d8  addc r13,#0x0
0de6da  mov r14,r0
0de6dc  mov r15,#0x1
0de6de  calls 0x0dfa30
0de6e2  movb RL1,[r0]
0de6e4  addb RL1,#0x1
0de6e6  movb [r0],RL1
0de6e8  mov r12,[r0+#0x8]
0de6ec  mov r13,[r0+#0xa]
0de6f0  mov r14,r12
0de6f2  mov r15,r13
0de6f4  mov r12,0xe76e
0de6f8  mov r13,0xe770
0de6fc  add r12,r14
0de6fe  addc r13,r15
0de700  add r12,#0x56
0de704  addc r13,#0x0
0de706  mov r14,r0
0de708  mov r15,#0x1
0de70a  calls 0x0dfa30
0de70e  cmpi1 r8,#0xb
0de710  jmpr cc_SLT,0x0de680
0de712  mov r8,0xccec
0de716  mov [r0+#0x6],r8
0de71a  mov r12,0xe76e
0de71e  mov r13,0xe770
0de722  add r12,#0x78
0de726  addc r13,#0x0
0de728  mov r14,#0x6
0de72a  add r14,r0
0de72c  mov r15,#0x2
0de72e  calls 0x0dfa30
0de732  mov r8,[r0+#0x6]
0de736  add r8,#0x1
0de738  mov [r0+#0x6],r8
0de73c  mov r12,0xe76e
0de740  mov r13,0xe770
0de744  add r12,#0x7a
0de748  addc r13,#0x0
0de74a  mov r14,#0x6
0de74c  add r14,r0
0de74e  mov r15,#0x2
0de750  calls 0x0dfa30
0de754  mov r8,[r0+#0x6]
0de758  add r8,#0x1
0de75a  mov [r0+#0x6],r8
0de75e  mov r12,0xe76e
0de762  mov r13,0xe770
0de766  add r12,#0x7c
0de76a  addc r13,#0x0
0de76c  mov r14,#0x6
0de76e  add r14,r0
0de770  mov r15,#0x2
0de772  calls 0x0dfa30
0de776  mov r8,0xccee
0de77a  mov r12,0xccf0
0de77e  mov [r0+#0x2],r8
0de782  mov [r0+#0x4],r12
0de786  mov r12,0xe76e
0de78a  mov r13,0xe770
0de78e  add r12,#0x7e
0de792  addc r13,#0x0
0de794  mov r14,#0x2
0de796  add r14,r0
0de798  mov r15,#0x4
0de79a  calls 0x0dfa30
0de79e  mov r8,[r0+#0x2]
0de7a2  mov r12,[r0+#0x4]
0de7a6  add r8,#0x1
0de7a8  addc r12,#0x0
0de7aa  mov [r0+#0x2],r8
0de7ae  mov [r0+#0x4],r12
0de7b2  mov r12,0xe76e
0de7b6  mov r13,0xe770
0de7ba  add r12,#0x82
0de7be  addc r13,#0x0
0de7c0  mov r14,#0x2
0de7c2  add r14,r0
0de7c4  mov r15,#0x4
0de7c6  calls 0x0dfa30
0de7ca  mov r8,[r0+#0x2]
0de7ce  mov r12,[r0+#0x4]
0de7d2  add r8,#0x1
0de7d4  addc r12,#0x0
0de7d6  mov [r0+#0x2],r8
0de7da  mov [r0+#0x4],r12
0de7de  mov r12,0xe76e
0de7e2  mov r13,0xe770
0de7e6  add r12,#0x86
0de7ea  addc r13,#0x0
0de7ec  mov r14,#0x2
0de7ee  add r14,r0
0de7f0  mov r15,#0x4
0de7f2  calls 0x0dfa30
0de7f6  mov r12,0xe76e
0de7fa  mov r13,0xe770
0de7fe  add r12,#0x8a
0de802  addc r13,#0x0
0de804  mov r14,#0xcca2
0de808  mov r15,#0x1
0de80a  calls 0x0dfa30
0de80e  mov r12,0xe76e
0de812  mov r13,0xe770
0de816  add r12,#0x8b
0de81a  addc r13,#0x0
0de81c  mov r14,#0xcca1
0de820  mov r15,#0x1
0de822  calls 0x0dfa30
0de826  add r0,#0x14
0de82a  mov r8,[r0+]
0de82c  rets
*/
