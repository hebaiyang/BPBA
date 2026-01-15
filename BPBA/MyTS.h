// MyTS.h: interface for the CMyTS class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MYTS_H__A1363D83_81AF_42AF_87FC_919A7386AC15__INCLUDED_)
#define AFX_MYTS_H__A1363D83_81AF_42AF_87FC_919A7386AC15__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Ob.h"
#include "Stack.h"
#include "MyList.h"
#include "VDS_NODE.h"
//#include "MainFrm.h"


struct TempCoil //用于记录交换的中间结果
{
	double minus;     //用于记录交换板卷的标号
	CString Coilnum[3];//用于记录交换板卷的板卷号
	double Obj;     //用于记录交换板卷后的目标函数值
};


class CMyTS  //禁忌搜索类
{
public:
	CStack FindFirststack(CList <CStack,CStack> &findlist);
	void DynamicPro(COb *pob);
	void Search_Tree(CList<CVDS_NODE,CVDS_NODE> &ParentList, int nparentnum,CList<CVDS_NODE,CVDS_NODE> &NodeList,CList<CStack,CStack> &VDS_mylist,float Initi);
	void GetStackList(CList<CStack,CStack> &VDS_mylist,CStack ts,CVDS_NODE *parent_node);
	void DynaSearch(CList<CStack,CStack> &VDS_mylist,CList<CVDS_NODE,CVDS_NODE> &NodeList,CList<CStack,CStack> &VDS_copymylist);
	void VDS(CMyList *ulist);
	void SwapOneToTwo();
	void Transition(COb *pob,int tn);
	bool CheckYuliu(CStack ts);
	int SwapTS();
	void ReSetmylist();
	int Swap4(CList<COb,COb> &list2,TempCoil *Change);
	void ReSet();
	double Round(double x);
	float GetPRI(COb pob);
	void SetOrder(CList<CStack,CStack> &Olist,int type);
	int VDS_GetBest(int num,int best);
	void VDS_Update(TempCoil Swap);
	bool VDS_Check(CString CN1,CString CN2);
	void VDS_Init();
	void VDS_Writemp(int num);
	double GetOther(CStack ts);
	double GetC2(CStack ts);
	double GetC1(CStack ts);
	void Swap3(int bn);
	int SearchNext(int num,int total,TempCoil *TChange);
	bool Mixmatch(CStack ts);
	bool CheckMatch(CStack ts);
	void Write(COb *pob,CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &list3,int *parameter,FILE *ffp);
	int GetSecond(int best);
	void Initial(CList<COb,COb> &list2,CList<CStack,CStack> &list3);
	void Writetemp(CList<COb,COb> &list2,int type,FILE *fp);
	bool CheckTabu(int index,int type);
	void UpdateTabu(int type);
	void check(int best,int num,int type,FILE *fp);
	int GetBest(TempCoil *TempC,int num);
	double GetObj(CList<CStack,CStack> &list3);
	int Swap2(CList<COb,COb> &list2,TempCoil *Change);
	void Getlist(CMyList *ulist,CStack ts);
	int Swap1(CList<COb,COb> &list2,TempCoil *Change);
	void MainT(COb *pob,CList<COb,COb> &list1,CList<COb,COb> &list2,CList<CStack,CStack> &list3,int *parameter,clock_t starttime,int dream,FILE *ffp);
	CMyTS();
	virtual ~CMyTS();
private: 
	TempCoil *Change;              //用于记录每代交换的中间结果
	TempCoil *Mid_Change;          //用于记录上一代交换的中间结果，主要目的用于加速禁忌搜索
	TempCoil *Ttemp;
	CMyList templist;              //用于记录可以与中心板卷匹配的板卷
	TempCoil BestC;                //用于记录整个算法中的最优解
	TempCoil TempbestC[1000];        //用于记录每次迭代过程中的最好解
	int ListIndex;                 //记录链表list的标号
	int tabuindex;                 //tabu表序号
	CString tabu[15][3];            //tabu表
//	CString VDS_tsbu[2][2];        //VDS_tabu表
	CString VDS_tabu[15][2];        //变深度禁忌搜索用的tabu表
	CList <CStack,CStack> mylist;  //用于存储当前交换后的数据
	CList <CStack,CStack> Blist;   //用于存储全局最好解
	CMyList *Uncoil;               //用于记录未排板卷的信息
    TempCoil *VDS_Change;          //用于记录变深度搜索时每一次交换的最好解
	CList <CStack,CStack> VDS_list;//用于存储变深度搜索当前交换后的数据，此变量与mylist不同，不是真正执行的交换步骤
	CMyList *VDS_Uncoil;           //用于记录变深度搜索时的未排板卷
	CList <CStack,CStack> InSerachList;         //用于内部交换时复制mylist，若不能够插入则还原成内部交换前的板卷
	CString DATA;
	int Search_index;
//	sttc_para para;
	int Total;
	int selectnum;
	int maxtolerance;
	double VDS_best;
	int Urgennum;
	float mini_cost;
	int mini_index;
	int node_num;
	bool is_update;
	float total_PRI;
	CList<CStack,CStack> nodelist;
};

class MyTS
{
public:
	MyTS(void);
public:
	~MyTS(void);
};

#endif // !defined(AFX_MYTS_H__A1363D83_81AF_42AF_87FC_919A7386AC15__INCLUDED_)
