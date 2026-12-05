/* Guarded virtual calls through a vtable slot at +0x10. */

//@ 0431FC -O2
void func_0431FC(int *p){ int *q=*(int**)((char*)p+0); if(q){ int *v=(int*)(*(int*)((char*)q+40)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }

//@ 04870C -O2
void func_04870C(int *p){ int *q=*(int**)((char*)p+0); if(q){ int *v=(int*)(*(int*)((char*)q+40)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }

//@ 167F30 -O2
void func_167F30(int *p){ int *q=*(int**)((char*)p+44); if(q){ int *v=(int*)(*(int*)((char*)q+40)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }

//@ 1EFF48 -O2
void func_1EFF48(int *p){ int *q=*(int**)((char*)p+1516); if(q){ int *v=(int*)(*(int*)((char*)q+52)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }

//@ 1F0114 -O2
void func_1F0114(int *p){ int *q=*(int**)((char*)p+1508); if(q){ int *v=(int*)(*(int*)((char*)q+52)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }

//@ 1F0230 -O2
void func_1F0230(int *p){ int *q=*(int**)((char*)p+1524); if(q){ int *v=(int*)(*(int*)((char*)q+52)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }
