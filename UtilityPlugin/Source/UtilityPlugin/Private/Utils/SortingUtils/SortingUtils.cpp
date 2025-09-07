/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "SortingUtils.h"


template <typename T> 
void USortingUtils::BubbleSortTrackIndex(TArray<T>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending) {
	// Set default output.
	OutOriginalIndexes.Empty();
	for (int32 i = 0; i < InElements.Num(); i++) {
		// Before we get to sorting, insert the original indexes.
		OutOriginalIndexes.EmplaceAt(i, i);
	}

	if (InElements.Num() < 2) { 
		// Nothing to sort.
		return; 
	}

	bool bIsUnsorted = true;
	while (bIsUnsorted) {
		bool bFoundSortable = false;

		for (int32 i = 0; i < InElements.Num(); i++) {
			if (InElements.IsValidIndex(i + 1)) {
				const T CurElement = InElements[i];
				const T NextElement = InElements[i+1];
				// If ascending, the next element must be smaller than the current. If not ascending, the next element must be bigger than the current. Else continue.
				if (!(bInAscending ? (NextElement < CurElement) : (NextElement > CurElement))) { 
					continue; 
				};

				bFoundSortable = true;

				// Swaps
				InElements[i+1] = CurElement;
				InElements[i] = NextElement;
				const int32 CurOriginalIndex = OutOriginalIndexes[i];
				const int32 NextOriginalIndex = OutOriginalIndexes[i+1];
				OutOriginalIndexes[i + 1] = CurOriginalIndex;
				OutOriginalIndexes[i] = NextOriginalIndex;
			}
		}

		if (!bFoundSortable) {
			bIsUnsorted = false;
		}
	}
}

void USortingUtils::BubbleSortTrackIndex_Int(TArray<int32>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending) {
	BubbleSortTrackIndex(InElements, OutOriginalIndexes, bInAscending);
}

void USortingUtils::BubbleSortTrackIndex_Float(TArray<float>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending) {
	BubbleSortTrackIndex(InElements, OutOriginalIndexes, bInAscending);
}

void USortingUtils::BubbleSortTrackIndex_DateTime(TArray<FDateTime>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending) {
	BubbleSortTrackIndex(InElements, OutOriginalIndexes, bInAscending);
}
