// Furnace.cpp: implementation of the CFurnace class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Furnace.h"
#include "MyList.h"
#include <assert.h>
//#include "Stack.h"
//#define XN 4
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CFurnace::CFurnace()
{
	if(Fur_type=="NNB")
		WMAX=160;
	if(Fur_type=="NHB")
		WMAX=160;
	if(Fur_type=="NNS")
		WMAX=105;
	if(Fur_type=="NHS")
		WMAX=105;
	else
	{
		WMAX=0;
	}
	
}

CFurnace::~CFurnace()
{
	if(this->ingot.GetCount()!=0)
		this->ingot.RemoveAll();
	if(this->ingot_in_knap.GetCount()!=0)
		this->ingot_in_knap.RemoveAll();
}

CFurnace & CFurnace::operator = (const CFurnace &r_fu)
{
	if(this==&r_fu)
		return *this;
	this->Fur_type=r_fu.Fur_type;
	this->WMAX=r_fu.WMAX;
	this->No=r_fu.No;
	this->center=r_fu.center;
	this->type_num=r_fu.type_num;
	this->lenth=r_fu.lenth;
// 	this->coils_in=r_fu.coils_in;
	this->start_time=r_fu.start_time;
	this->finish_time=r_fu.finish_time;
	this->weight=r_fu.weight;
	this->height=r_fu.height;
	this->cost=r_fu.cost;
	this->index=r_fu.index;
	this->reducost=r_fu.reducost;

	POSITION pos=r_fu.ingot.GetHeadPosition();
	int loop=r_fu.ingot.GetCount();
	if(this->ingot.GetCount()!=0)
	    this->ingot.RemoveAll();
	for(int i=0;i<loop;i++)
	{
		COb ing=r_fu.ingot.GetAt(pos);
		this->ingot.AddTail(ing);
		r_fu.ingot.GetNext(pos);
		this->coils_in[i+1]=r_fu.coils_in[i+1];
	}

	if(this->ingot_in_knap.GetCount()!=0)
		this->ingot_in_knap.RemoveAll();
	pos=r_fu.ingot_in_knap.GetHeadPosition();
	while(pos)
	{
		COb ing=r_fu.ingot_in_knap.GetAt(pos);
		this->ingot_in_knap.AddTail(ing);
		r_fu.ingot_in_knap.GetNext(pos);
	}
	return *this;

}
CFurnace::CFurnace(const CFurnace &theSource)
{
	Fur_type=theSource.Fur_type;
	WMAX=theSource.WMAX;
	No=theSource.No;
	center=theSource.center;
	type_num=theSource.type_num;
	lenth=theSource.lenth;
// 	this->coils_in=r_fu.coils_in;
	start_time=theSource.start_time;
	finish_time=theSource.finish_time;
	weight=theSource.weight;
	height=theSource.height;
	cost=theSource.cost;
	index=theSource.index;
	reducost=theSource.reducost;

	POSITION pos=theSource.ingot.GetHeadPosition();
	int loop=theSource.ingot.GetCount();
	if(ingot.GetCount()!=0)
	    ingot.RemoveAll();
	for(int i=0;i<loop;i++)
	{
		COb ing=theSource.ingot.GetAt(pos);
		ingot.AddTail(ing);
		theSource.ingot.GetNext(pos);
		coils_in[i+1]=theSource.coils_in[i+1];
	}

	if(ingot_in_knap.GetCount()!=0)
		ingot_in_knap.RemoveAll();
	pos=theSource.ingot_in_knap.GetHeadPosition();
	while(pos)
	{
		COb ing=theSource.ingot_in_knap.GetAt(pos);
		ingot_in_knap.AddTail(ing);
		theSource.ingot_in_knap.GetNext(pos);
	}
}


