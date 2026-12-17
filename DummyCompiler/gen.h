#ifndef GEN_H
#define GEN_H

void InitGen(void);
void GenFunctionHeader(const char* name, int stack_size);
void GenParamToStack(int param_index, int stack_offset);
void GenLoadVar(int stack_offset);
void GenLoadNum(int value);
void GenPush(void);
void GenAdd(void);
void GenSub(void);
void GenStoreVar(int stack_offset);
void GenCallFunc(const char* name, int arg_count);
int  GenStringLiteral(const char* str);
void GenCallPrintf(int str_id, int arg_count);
void GenReturnExpr(void);
void GenFunctionEnd(void);
void LinkOutput(void);

#endif /* GEN_H */
