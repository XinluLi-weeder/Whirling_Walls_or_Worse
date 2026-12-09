// Resolution-independent illustrated tutorial. No external textures or network assets.
#include "HallwayGame.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void AHallwayHUD::DrawTutorial(const AHallwayPuzzle* P)
{
    const float X=(Canvas->SizeX-1040*Scale)*.5f,Y=(Canvas->SizeY-540*Scale)*.5f;
    const FLinearColor Gold(1,.77,.38),Ink(.035,.055,.07),White(.96,.95,.88),Muted(.69,.77,.8);
    const FLinearColor Sage(.48,.68,.55),Blue(.43,.63,.78),Rose(.72,.49,.61),Sand(.8,.67,.43);
    const int32 Page=FMath::Clamp(P->TutorialPage,0,2);
    auto Rect=[&](float A,float B,float W,float H,FLinearColor C){DrawRect(C,X+A*Scale,Y+B*Scale,W*Scale,H*Scale);};
    auto Text=[&](const FString& S,float A,float B,FLinearColor C,float Z=1.f){DrawText(S,C,X+A*Scale,Y+B*Scale,GEngine->GetMediumFont(),Scale*Z);};
    auto Line=[&](FVector2D A,FVector2D B,FLinearColor C,float Weight=2.f){DrawLine(X+A.X*Scale,Y+A.Y*Scale,X+B.X*Scale,Y+B.Y*Scale,C,Weight*Scale);};
    auto Poly=[&](const TArray<FVector2D>& Points,FLinearColor C)
    {
        TArray<FCanvasUVTri> Triangles;
        for(int32 I=1;I+1<Points.Num();++I)
        {
            FCanvasUVTri T;
            T.V0_Pos=FVector2D(X,Y)+Points[0]*Scale;T.V1_Pos=FVector2D(X,Y)+Points[I]*Scale;T.V2_Pos=FVector2D(X,Y)+Points[I+1]*Scale;
            T.V0_UV=T.V1_UV=T.V2_UV=FVector2D::ZeroVector;
            T.V0_Color=T.V1_Color=T.V2_Color=C;Triangles.Add(T);
        }
        Canvas->K2_DrawTriangle(nullptr,Triangles);
    };
    auto Arrow=[&](FVector2D A,FVector2D B,FLinearColor C)
    {
        const FVector2D D=(B-A).GetSafeNormal(),N(-D.Y,D.X);
        Line(A,B,C,3);Poly({B,B-D*13+N*7,B-D*13-N*7},C);
    };
    auto Cube=[&](float A,float B,float S)
    {
        Poly({{A,B},{A+S,B+S*.32},{A+S,B+S*1.32},{A,B+S}},Sage);
        Poly({{A+S,B+S*.32},{A+S*1.7,B},{A+S*1.7,B+S},{A+S,B+S*1.32}},Blue);
        Poly({{A,B},{A+S*.7,B-S*.32},{A+S*1.7,B},{A+S,B+S*.32}},Sand);
        Line({A+S*.5f,B+S*.16f},{A+S*.5f,B+S*1.16f},Ink);
        Line({A,B+S*.5f},{A+S,B+S*.82f},Ink);
        Line({A+S,B+S*.82f},{A+S*1.7f,B+S*.5f},Ink);
    };
    // Three colored chunks of the same schematic bed; separated in the left example.
    auto Bed=[&](float A,float B,float S,bool Aligned)
    {
        const float Gap=Aligned?0:15;
        Rect(A,B-Gap,10*S,67*S,Sage);
        Rect(A+10*S,B+20*S-Gap,38*S,24*S,Sage);
        Rect(A+48*S+Gap,B+20*S,48*S,24*S,Blue);
        Rect(A+96*S+Gap*2,B+20*S+Gap,38*S,24*S,Sand);
        Rect(A+125*S+Gap*2,B+20*S+Gap,9*S,47*S,Sand);
        Rect(A+14*S,B+14*S-Gap,26*S,9*S,White);
        Rect(A+18*S,B+44*S-Gap,7*S,23*S,Sage);
    };
    Rect(0,0,1040,540,Ink);Rect(0,0,1040,4,Gold);
    Text(TEXT("HOW TO PLAY"),32,24,Gold,1.7f);
    Text(P->bPhysicalControl?TEXT("PHYSICAL CONTROLLER"):TEXT("MOUSE + KEYBOARD"),745,30,Muted,.85f);
    const TCHAR* Titles[]={TEXT("01  TURN & LOOK"),TEXT("02  ALIGN THE PIECES"),TEXT("03  BRING IT HOME")};
    Text(Titles[Page],32,72,White,1.25f);
    for(int32 I=0;I<3;++I)Rect(32+I*174,105,160,3,I==Page?Gold:FLinearColor(.16,.23,.26));
    Rect(32,126,538,308,FLinearColor(.07,.105,.13));
    if(Page==0)
    {
        // Cutaway room diagram: four walls around a fixed floor, ceiling above.
        Poly({{96,195},{180,228},{180,352},{96,394}},P->FaceColor(0)*.75f);
        Poly({{180,228},{290,228},{290,352},{180,352}},P->FaceColor(1)*.75f);
        Poly({{290,228},{400,228},{400,352},{290,352}},P->FaceColor(2)*.75f);
        Poly({{400,228},{488,195},{488,394},{400,352}},P->FaceColor(3)*.75f);
        Poly({{96,394},{180,352},{400,352},{488,394}},FLinearColor(.21,.25,.26));
        Poly({{96,195},{180,153},{400,153},{488,195}},Sand*.8f);
        Line({96,394},{488,394},Muted);Line({180,352},{400,352},Muted);
        Text(TEXT("A"),115,285,White,1.4f);Text(TEXT("B"),220,253,White,1.4f);
        Text(TEXT("C"),344,253,White,1.4f);Text(TEXT("D"),449,285,White,1.4f);
        Text(TEXT("E  CEILING"),254,168,Ink,.85f);Text(TEXT("FIXED FLOOR"),246,374,White,.75f);
        Rect(191,304,32,13,P->FaceColor(0));Rect(240,326,32,13,P->FaceColor(1));
        Rect(295,310,32,13,P->FaceColor(2));Rect(369,298,40,13,P->FaceColor(3));
        Line({126,306},{207,311},P->FaceColor(0));Line({230,275},{256,332},P->FaceColor(1));
        Line({350,275},{311,316},P->FaceColor(2));Line({453,306},{389,305},P->FaceColor(3));
        Arrow({115,253},{115,220},Gold);Arrow({449,220},{449,253},Gold);
        Text(TEXT("FIVE ROTATING FACES / ONE FIXED FLOOR"),105,410,Muted,.75f);
        Text(TEXT("Move a face. Its pieces move with it."),608,144,Gold,1.1f);
        Text(TEXT("Colors and lines show which face owns each piece."),608,180,Muted,.85f);
        Text(P->bPhysicalControl?TEXT("Turn the controller's five movable faces."):TEXT("Click a face or A-E below; keys 1-5 also select."),608,221,White,.93f);
        Text(P->bPhysicalControl?TEXT("Tilt / turn the whole box to look around."):TEXT("Press Q / E to turn the selected face by 90 deg."),608,251,White,.93f);
        Text(P->bPhysicalControl?TEXT("Wait for 'Controller connected' before playing."):TEXT("Hold right mouse and drag to look around."),608,281,White,.93f);
        if(P->bPhysicalControl)
        {
            Cube(642,349,40);Arrow({622,366},{601,366},Gold);Arrow({724,366},{745,366},Gold);
            Text(TEXT("Turn a face = move pieces"),772,343,Muted,.85f);
            Text(TEXT("Tilt the box = look around"),772,370,Muted,.85f);
        }
        else
        {
            Rect(615,336,67,50,FLinearColor(.19,.27,.3));Text(TEXT("Q"),639,349,Gold,1.4f);
            Rect(694,336,67,50,FLinearColor(.19,.27,.3));Text(TEXT("E"),718,349,Gold,1.4f);
            Text(TEXT("-90 deg     +90 deg"),616,398,Muted,.8f);
            Rect(810,336,170,50,FLinearColor(.19,.27,.3));Text(TEXT("RIGHT MOUSE"),834,354,Gold,.9f);
            Text(TEXT("Hold + drag to look"),824,398,Muted,.8f);
        }
    }
    else if(Page==1)
    {
        Text(TEXT("NOT YET"),82,156,Rose,1.1f);Text(TEXT("ALIGNED"),355,156,Gold,1.1f);
        Bed(65,231,1.2f,false);Bed(340,231,1.4f,true);
        Arrow({273,275},{317,275},Gold);
        Line({375,348},{387,360},Sage,4);Line({387,360},{412,332},Sage,4);
        Text(TEXT("Pieces are separated"),70,392,Muted,.85f);
        Text(TEXT("One complete shape"),343,392,White,.85f);
        Text(TEXT("Align ALL pieces of ONE furniture item."),608,144,Gold,1.06f);
        Text(TEXT("Turn its faces until the pieces form a whole."),608,187,White,.95f);
        Text(TEXT("Each face must reach that item's target angle."),608,217,White,.95f);
        Text(FString::Printf(TEXT("Allowed angle error: +/- %.1f degrees."),FMath::Clamp(P->AlignmentTolerance,0.f,10.f)),608,258,Muted,.95f);
        Text(FString::Printf(TEXT("Stop turning for %.1f seconds."),P->AlignmentHoldSeconds),608,288,Muted,.95f);
        Rect(608,333,400,48,FLinearColor(.23,.25,.18));Text(TEXT("ALIGNED! = READY TO ASSEMBLE"),626,349,Gold,1.f);
        Text(TEXT("Touching pieces alone does not count."),608,402,Muted,.9f);
    }
    else
    {
        if(P->bPhysicalControl)
        {
            const float Sway=P->bReducedMotion?0.f:5.f*FMath::Sin(GetWorld()->GetTimeSeconds()*4.f);
            Cube(100+Sway,238,67);
            Arrow({94,276},{67,276},Gold);Arrow({227,276},{255,276},Gold);
            Text(TEXT("SHAKE THE BOX"),99,374,Gold,.9f);
        }
        else
        {
            Rect(73,239,183,70,FLinearColor(.24,.33,.35));Rect(79,245,171,55,FLinearColor(.12,.19,.23));
            Text(TEXT("SPACE"),120,259,Gold,1.8f);Text(TEXT("PRESS TO CONFIRM"),88,374,Gold,.9f);
        }
        Arrow({278,272},{321,272},Gold);
        Rect(339,190,193,152,FLinearColor(.12,.18,.2));Line({350,324},{521,324},Muted);
        Bed(352,221,1.2f,true);
        Line({450,180},{450,161},Gold);Line({465,189},{482,176},Gold);Line({432,189},{418,176},Gold);
        Text(TEXT("FURNITURE RESTORED"),344,374,White,.85f);
        Text(TEXT("Wait for the large ALIGNED prompt."),608,144,Gold,1.1f);
        Text(P->bPhysicalControl?TEXT("Shake the box back and forth to confirm."):TEXT("Press SPACE or click ASSEMBLE to confirm."),608,192,White,.95f);
        Text(P->bPhysicalControl?TEXT("Keep its rotating faces in their aligned positions."):TEXT("No need to move the pieces by hand."),608,222,White,.9f);
        Text(TEXT("Watch the furniture travel back to its home."),608,271,Muted,.95f);
        Text(TEXT("It stays there while you solve the next item."),608,301,Muted,.95f);
        Rect(608,347,400,46,FLinearColor(.18,.26,.22));Text(TEXT("RESTORE ONE ITEM AT A TIME"),633,362,Sage,1.05f);
        Text(TEXT("Complete the bed, cabinet, desk and window."),608,413,Muted,.9f);
    }
    Text(TEXT("Illustrations are schematic.  |  F1: reopen tutorial  |  Esc: menu"),32,447,Muted,.8f);
    float MX=0,MY=0;PlayerOwner->GetMousePosition(MX,MY);
    auto Button=[&](float A,float W,const FString& Label,bool Enabled=true)
    {
        const bool Hover=MX>=X+A*Scale&&MX<=X+(A+W)*Scale&&MY>=Y+472*Scale&&MY<=Y+516*Scale;
        Rect(A,472,W,44,Enabled?(Hover?FLinearColor(.32,.39,.33):FLinearColor(.17,.25,.27)):FLinearColor(.08,.12,.15));
        Text(Label,A+18,486,Enabled?White:Muted*.5f,.95f);
    };
    Button(32,210,TEXT("Back to menu"));
    Text(FString::Printf(TEXT("%d / 3"),Page+1),330,486,Gold,1.f);
    Button(490,178,TEXT("Previous"),Page>0);
    Button(700,308,Page<2?TEXT("Next step  >"):(P->bGameStarted?TEXT("Got it - resume"):TEXT("Got it - start playing")));
}
