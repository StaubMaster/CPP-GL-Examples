#include "Change3D/General/Collection.hpp"

#include "Ray3D_Hit.hpp"
#include "ValueType/Ray/Hit/F3Type.hpp"

#include "Generics/Loop/Binary/.hpp"



bool Change3D::Collection::IndicatorsIsVisible() const
{
	return Container::Loop::CheckAny(Changes, &Change3D::Base::IndicatorsIsVisible);
}
void Change3D::Collection::IndicatorsShow()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::IndicatorsShow);
}
void Change3D::Collection::IndicatorsHide()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::IndicatorsHide);
}

void Change3D::Collection::IndicatorsDisplay()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::IndicatorsDisplay);
}

void Change3D::Collection::IndicatorsUpdateColor()
{
}
void Change3D::Collection::IndicatorsUpdateScale(float scale)
{
	(void)scale;
}
void Change3D::Collection::IndicatorsUpdateTrans()
{
}

void Change3D::Collection::IndicatorsUpdate(const View3D & view, const DisplaySize & display_size)
{
	Container::Loop::Invoke(Changes, &Change3D::Base::IndicatorsUpdate, view, display_size);
}

RayHitF3 Change3D::Collection::IndicatorsFind(const RayF3 & ray)
{
	RayHitF3Type<Base *> hit(nullptr);

	for (unsigned int i = 0; i < Changes.Count(); i++)
	{
		if (Changes[i] != nullptr)
		{
			hit.Consider(Changes[i] -> IndicatorsFind(ray), Changes[i]);
		}
	}

	if (hit.Is())
	{
		for (unsigned int i = 0; i < Changes.Count(); i++)
		{
			if (Changes[i] != hit.Data)
			{
				Changes[i] -> MakeOther();
			}
		}
	}

	Hovering = hit.Data;
	return hit;
}



bool Change3D::Collection::IsNone() const
{
	return Container::Loop::CheckAll(Changes, &Change3D::Base::IsNone);
}
bool Change3D::Collection::IsHovering() const
{
	return Container::Loop::CheckAny(Changes, &Change3D::Base::IsHovering);
}
bool Change3D::Collection::IsSelected() const
{
	return Container::Loop::CheckAny(Changes, &Change3D::Base::IsSelected);
}

void Change3D::Collection::MakeNone()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::MakeNone);
}
void Change3D::Collection::MakeOther()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::MakeOther);
}
void Change3D::Collection::MakeDone()
{
	Container::Loop::Invoke(Changes, &Change3D::Base::MakeDone);
}

void Change3D::Collection::MakeL()
{
	if (Hovering != nullptr)
	{
		Hovering -> MakeL();
	}
}
void Change3D::Collection::MakeR()
{
	if (Hovering != nullptr)
	{
		Hovering -> MakeR();
	}
}



void Change3D::Collection::Update(const RayF3 & ray)
{
	Container::Loop::Invoke(Changes, &Change3D::Base::Update, ray);
}
