// VDS_NODE.h: interface for the CVDS_NODE class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VDS_NODE_H__B6D84151_D995_4E57_962A_6B4362C67CAF__INCLUDED_)
#define AFX_VDS_NODE_H__B6D84151_D995_4E57_962A_6B4362C67CAF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "VDS_NODE.h"
#include "stack.h"
class CVDS_NODE  
{
public:
		CVDS_NODE();
	virtual ~CVDS_NODE();
	int parentnode;      //父节点的标号
	CList <int,int > childnode;  //子节点的标号集
	float fcost;//费用
	CList<CStack,CStack> nStack_left; //为操作炉子链表
	CList<CStack,CStack> Rlist;       //结果链表
	int nCurrebt_Stack;          //当前操作炉子标号
	int nlast_Stack;             //上一个炉子
	CString coilnum[2];          //当前交换两板卷号
	int nIndex;                  //在链表中的位置
	CStack CurrentStack;         //当前炉子的状态
    CVDS_NODE & operator = (const CVDS_NODE &r_ob);
	CVDS_NODE(const   CVDS_NODE&  source); 
};

#endif // !defined(AFX_VDS_NODE_H__B6D84151_D995_4E57_962A_6B4362C67CAF__INCLUDED_)
