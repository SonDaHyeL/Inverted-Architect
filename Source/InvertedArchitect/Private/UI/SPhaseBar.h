#pragma once

#include "Widgets/SLeafWidget.h"

/** 큐브를 얼마나 완성했는지 보여주는 막대. 단계가 끝날 때마다 등이 하나씩 켜진다. */
class SPhaseBar : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SPhaseBar) {}
		SLATE_ATTRIBUTE(int32, NumDone)
		SLATE_ATTRIBUTE(int32, NumPhases)
		SLATE_ARGUMENT(const FSlateBrush*, Track)
		SLATE_ARGUMENT(const FSlateBrush*, Fill)
		SLATE_ARGUMENT(const FSlateBrush*, Lamp)
		SLATE_ARGUMENT(const FSlateBrush*, LampLit)
	SLATE_END_ARGS()

	void Construct(const FArguments& Args);

	virtual void Tick(const FGeometry& Geometry, double Time, float DeltaTime) override;
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& Culling, FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle& Style, bool bParentEnabled) const override;
	virtual FVector2D ComputeDesiredSize(float Scale) const override;

private:
	TAttribute<int32> NumDone;
	TAttribute<int32> NumPhases;
	const FSlateBrush* Track = nullptr;
	const FSlateBrush* Fill = nullptr;
	const FSlateBrush* Lamp = nullptr;
	const FSlateBrush* LampLit = nullptr;

	/** 막대가 찬 정도. 끝난 단계의 수를 부드럽게 따라간다. */
	float Shown = 0;
	int32 Lit = 0;
	/** 마지막 등이 켜진 뒤 흐른 시간. */
	float LitTime = 100.f;
};
