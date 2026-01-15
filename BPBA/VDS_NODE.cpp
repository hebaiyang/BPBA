// VDS_NODE.cpp: implementation of the CVDS_NODE class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VDS_NODE.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CVDS_NODE::CVDS_NODE()
{
	fcost=10000000;
}

CVDS_NODE::~CVDS_NODE()
{

}
CVDS_NODE & CVDS_NODE::operator =(const CVDS_NODE &r_ob)
{
	int i;
	if(this==&r_ob)
		return *this;
	for(int i=0;i<r_ob.childnode.GetCount();i++)
	{
		int j=r_ob.childnode.GetAt(r_ob.childnode.FindIndex(i));
		this->childnode.AddTail(j);
	}
	for(i=0;i<r_ob.nStack_left.GetCount();i++)
	{
		CStack ts=r_ob.nStack_left.GetAt(r_ob.nStack_left.FindIndex(i));
		this->nStack_left.AddTail(ts);
	}
	for(i=0;i<r_ob.Rlist.GetCount();i++)
	{
		CStack ts=r_ob.Rlist.GetAt(r_ob.Rlist.FindIndex(i));
		this->Rlist.AddTail(ts);
	}
	this->coilnum[0]=r_ob.coilnum[0];
	this->coilnum[1]=r_ob.coilnum[1];
	this->fcost=r_ob.fcost;
	this->nCurrebt_Stack=r_ob.nCurrebt_Stack;
	this->nlast_Stack=r_ob.nlast_Stack;
	this->nIndex=r_ob.nIndex;
	this->CurrentStack=r_ob.CurrentStack;
	this->parentnode=r_ob.parentnode;
//	this->nStack_index=r_ob.nStack_index;
	return *this;
}
CVDS_NODE::CVDS_NODE(const   CVDS_NODE&   source)   
{   
          //加你要的操作
//	childnode=source.childnode;
	int i;
	for(int i=0;i<source.childnode.GetCount();i++)
	{
		int j=source.childnode.GetAt(source.childnode.FindIndex(i));
		childnode.AddTail(j);
	}
	for(i=0;i<source.Rlist.GetCount();i++)
	{
		CStack ts=source.Rlist.GetAt(source.Rlist.FindIndex(i));
		this->Rlist.AddTail(ts);
	}
	coilnum[0]=source.coilnum[0];
	coilnum[1]=source.coilnum[1];
	fcost=source.fcost;
	nCurrebt_Stack=source.nCurrebt_Stack;
	nlast_Stack=source.nlast_Stack;
//	nStack_index=source.nStack_index;
	for(i=0;i<source.nStack_left.GetCount();i++)
	{
		CStack ts=source.nStack_left.GetAt(source.nStack_left.FindIndex(i));
		nStack_left.AddTail(ts);
	}
	parentnode=source.parentnode;
	nIndex=source.nIndex;
	CurrentStack=source.CurrentStack;
}   
