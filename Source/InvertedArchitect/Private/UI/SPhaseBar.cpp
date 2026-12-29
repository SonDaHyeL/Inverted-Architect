#include "UI/SPhaseBar.h"

#include "Rendering/DrawElements.h"

namespace
{
	constexpr float BarWidth = 320.f;
	constexpr float BarHeight = 14.f;
	constexpr float FillInset = 3.f;
	constexpr float LampSize = 40.f;		// 빛이 번지는 자리까지의 크기
	constexpr float LampRadius = 11.f;
	constexpr float FillSpeed = 4.f;
	constexpr float PopSeconds = 0.45f;		// 등이 켜지며 커졌다 돌아오는 시간
}

void SPhaseBar::Construct(const FArguments& Args)
{
	NumDone = Args._NumDone;
	NumPhases = Args._NumPhases;
	Track = Args._Track;
	Fill = Args._Fill;
	Lamp = Args._Lamp;
	LampLit = Args._LampLit;
}

FVector2D SPhaseBar::ComputeDesiredSize(float) const
{
	return FVector2D(BarWidth + LampRadius, LampRadius * 2 + 4);
}

void SPhaseBar::Tick(const FGeometry&, double, float DeltaTime)
{
	const int32 Goal = NumDone.Get();
	Shown = FMath::FInterpTo(Shown, static_cast<float>(Goal), DeltaTime, FillSpeed);
	if (FMath::Abs(Shown - Goal) < 0.01f)
	{
		Shown = Goal;
	}
	LitTime += DeltaTime;
	const int32 NewLit = FMath::Min(FMath::FloorToInt32(Shown + 0.06f), Goal);	// 빛이 닿을 때 켜진다.
	if (NewLit > Lit)
	{
		LitTime = 0;
	}
	Lit = NewLit;
}

int32 SPhaseBar::OnPaint(const FPaintArgs&, const FGeometry& Geometry, const FSlateRect&, FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle& Style, bool) const
{
	const int32 Num = FMath::Max(NumPhases.Get(), 1);
	const float Middle = Geometry.GetLocalSize().Y * 0.5f;
	const auto Draw = [&](int32 OnLayer, const FSlateBrush* Brush, const FVector2f& Place, const FVector2f& Size)
	{
		FSlateDrawElement::MakeBox(Out, OnLayer, Geometry.ToPaintGeometry(Size, FSlateLayoutTransform(Place)), Brush, ESlateDrawEffect::None, Style.GetColorAndOpacityTint());
	};
	Draw(Layer, Track, FVector2f(0, Middle - BarHeight * 0.5f), FVector2f(BarWidth, BarHeight));
	const float Length = (BarWidth - FillInset * 2) * FMath::Clamp(Shown / Num, 0.f, 1.f);
	if (Length > BarHeight - FillInset * 2)
	{
		Draw(Layer + 1, Fill, FVector2f(FillInset, Middle - BarHeight * 0.5f + FillInset), FVector2f(Length, BarHeight - FillInset * 2));
	}
	for (int32 Index = 1; Index <= Num; ++Index)
	{
		const float Pop = Index == Lit ? FMath::Max(1.f - LitTime / PopSeconds, 0.f) : 0.f;
		const float Size = LampSize * (1.f + 0.45f * Pop * Pop);
		Draw(Layer + 2, Index <= Lit ? LampLit : Lamp, FVector2f(BarWidth * Index / Num - Size * 0.5f, Middle - Size * 0.5f), FVector2f(Size, Size));
	}
	return Layer + 2;
}
