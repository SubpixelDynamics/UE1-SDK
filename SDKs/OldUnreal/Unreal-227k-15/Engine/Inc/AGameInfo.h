	AGameInfo() {}

	void PostBeginPlay();
	void Destroy();
	
	static void StripColorCodes(FString& Str);
	static const TCHAR* MakeColorCode(const FColor& C);
	static void SanitizeString(FString& Str);
