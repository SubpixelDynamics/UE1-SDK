	AGrassDecoSchool() {}
	void CleanupGrassChildren();
	void RefreshDeco();
	void PostLoad();
	UBOOL ShouldExportProperty(UProperty* Property) const;
	void ScriptDestroyed();
	void PostEditMove();
	void NoteDuplicate(AActor* Src);
	void onPropertyChange(UProperty* Property, UProperty* OuterProperty);
	void RenderSelectInfo(FSceneNode* Frame);
	FBox GetVisibilityBox();
