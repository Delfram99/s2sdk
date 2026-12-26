#ifndef ISOUNDEVENTMANAGER_H
#define ISOUNDEVENTMANAGER_H

#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstring.h>
#include <tier0/utlstringtoken.h>
#include <tier0/utlvector.h>
#include <resourcefile/resourcetype.h>

class CSoundEvent;
class CSosFieldData;
class KeyValues;
class KeyValues3;

// Soundevent database of the sound system. It is the second base of ISoundOpSystem,
// reach it by upcasting an ISoundOpSystem pointer.
// Soundevents and soundevent stacks are identified by the hash of their lowercase name.
abstract_class ISoundEventManager
{
public:
	// AMNOTE: bUnk is ignored.
	virtual uint32 GetSoundEventHash( const char *pName, bool bUnk ) = 0;
	virtual bool IsValidSoundEvent( uint32 nSoundEventHash ) = 0;
	// Returns nullptr for an unknown soundevent.
	virtual const char *GetSoundEventName( uint32 nSoundEventHash ) = 0;
	virtual bool HasSoundEvent( const char *pName ) = 0;

	virtual CSoundEvent *GetSoundEvent( uint32 nSoundEventHash, bool bLogIfMissing ) = 0;
	virtual CSoundEvent *GetSoundEvent( const char *pName ) = 0;

	virtual ResourceHandle_t GetSoundEventResource( const char *pName ) = 0;
	// Requires the tools asset system.
	virtual bool IsSoundEventInFirstMod( const char *pName ) = 0;
	virtual void GetSoundEventNames( CUtlVector<const char *> *pOut ) = 0;
	virtual void GetSoundEventNames( CUtlVector<CUtlString> *pOut ) = 0;
	virtual void GetSoundEventNamesForResource( CUtlVector<const char *> *pOut, ResourceHandle_t hResource ) = 0;
	virtual void GetSoundEventNameCompletions( const char *pPartial, CUtlVector<CUtlString> *pOut ) = 0;
	virtual void WriteSoundEventDefinitionsToKV3( const char **ppNamePrefix, void *pExportContext, CUtlVector<const char *> *pNames ) = 0;
	virtual void ReleaseSoundEvent( CSoundEvent *pSoundEvent ) = 0;
	virtual bool RemoveSoundEvent( const char *pName ) = 0;
	virtual void RemoveAllSoundEvents() = 0;

	virtual uint32 GetSoundEventStackHash( uint32 nSoundEventHash ) = 0;
	virtual uint32 GetSoundEventStackHash( const char *pName ) = 0;
	virtual void GetSoundEventStackName( uint32 nSoundEventHash, CUtlString *pOut ) = 0;

	virtual void *GetSoundEventStackInfo( uint32 nSoundEventHash ) = 0;
	virtual bool IsSoundEventCustomStack( uint32 nSoundEventHash ) = 0;

	virtual uint32 GetSoundEventDefinitionBaseHash( uint32 nSoundEventHash, int nIndex ) = 0;
	virtual uint32 GetSoundEventDefinitionBaseHash( const char *pName, int nIndex ) = 0;
	virtual void GetSoundEventDefinitionBaseName( uint32 nSoundEventHash, CUtlString *pOut, int nIndex ) = 0;
	virtual void GetSoundEventDefinitionBaseField( uint32 nSoundEventHash, CUtlString *pOut, int nIndex ) = 0;
	virtual int GetSoundEventDefinitionBaseCount( uint32 nSoundEventHash ) = 0;
	virtual int GetSoundEventDefinitionBaseCount( const char *pName ) = 0;

	virtual bool ShouldPreloadSoundEventVsnds( const char *pName ) = 0;
	virtual void *GetSoundEventGroups( uint32 nSoundEventHash ) = 0;
	virtual void *GetSoundEventGroups( const char *pName ) = 0;
	// Returns -1.0 for an unknown soundevent and 0.0 when the soundevent has no vsnd_duration.
	virtual float GetSoundDuration( const char *pName ) = 0;
	virtual float GetSoundDuration( uint32 nSoundEventHash ) = 0;
	virtual const char *GetSoundEventVsndName( const char *pName, bool bUseVsndFields ) = 0;
	virtual void GetSoundEventVsndNames( const char *pName, CUtlVector<CUtlString> *pOut, bool bUseVsndFields ) = 0;
	virtual void PreloadSoundEventVsnds( uint32 nSoundEventHash, int16 nMemoryPriority ) = 0;
	virtual void PreloadSoundEventVsnds( const char *pName, int16 nMemoryPriority ) = 0;

	// AMNOTE: bUnk is ignored.
	virtual bool AddSoundEvent( const char *pName, KeyValues3 *pKeyValues3, ResourceHandle_t hResource, bool bOverwrite, bool bNoDefer, bool bUnk ) = 0;

	virtual bool AddSoundEvents( KeyValues3 *pKeyValues3, ResourceHandle_t hResource ) = 0;
	virtual void LoadDeferredSoundEvents() = 0;
	virtual bool CopySoundEvent( const char *pName, const char *pBaseName, ResourceHandle_t hResource ) = 0;

	virtual bool AddNewSoundEvent( const char *pName, ResourceHandle_t hResource ) = 0;

	virtual bool SetSoundEventStackName( const char *pName, const char *pStackName ) = 0;
	virtual bool SetSoundEventDefinitionFieldByName( const char *pName, const char *pFieldName, const CSosFieldData &data ) = 0;
	virtual bool SetSoundEventKeyValue( const char *pName, const char *pKey, const char *pValue ) = 0;
	virtual bool HasSoundEventDefinitionField( CSoundEvent *pSoundEvent, CUtlStringToken nFieldToken, int nElement ) = 0;
	virtual bool HasSoundEventDefinitionField( const char *pName, const char *pFieldName, int nElement ) = 0;

	virtual bool SetSoundEventDefinitionField( CSoundEvent *pSoundEvent, CUtlStringToken nFieldToken, const CSosFieldData &data, int nElement ) = 0;

	// AMNOTE: nUnk2 is ignored.
	virtual bool SetSoundEventFieldArraySelection( CSoundEvent *pSoundEvent, CUtlStringToken nFieldToken, int nElement, int nUnk2 ) = 0;
	// ISoundOpSystem always passes false for bIgnoreBaseEvents here.
	virtual int GetSoundEventFieldElementCount( uint32 nSoundEventHash, CUtlStringToken nFieldToken, bool *pIsStaticField, bool bIgnoreBaseEvents ) = 0;
	virtual int GetSoundEventDefinitionFieldValueCount( uint32 nSoundEventHash, CUtlStringToken nFieldToken, bool bIgnoreBaseEvents ) = 0;
	virtual bool GetSoundEventDefinitionField( uint32 nSoundEventHash, CUtlStringToken nFieldToken, float **ppOut, int nElement, bool bIgnoreBaseEvents ) = 0;
	virtual bool GetSoundEventDefinitionField( uint32 nSoundEventHash, CUtlStringToken nFieldToken, CUtlString *pOut, int nElement, bool bIgnoreBaseEvents ) = 0;
	virtual bool GetSoundEventDefinitionField( uint32 nSoundEventHash, CUtlStringToken nFieldToken, KeyValues3 *pOut, int nElement, bool bIgnoreBaseEvents ) = 0;
	virtual void EnableSoundEventOverrides() = 0;
	virtual void DisableSoundEventOverrides() = 0;
	virtual void RestoreOverriddenSoundEvents() = 0;
	virtual bool ConvertSoundEventKVToKV3( KeyValues *pKeyValues, KeyValues3 *pKeyValues3 ) = 0;
	virtual void CompareSoundEvents( const char *pName, const char *pOtherName ) = 0;
	virtual bool GetSoundEventVoiceGraph( uint32 nSoundEventHash, CUtlString *pOut ) = 0;
	virtual void ListDeferredSoundEvents() = 0;
	virtual void ClearDeferredSoundEvents() = 0;
	virtual bool GetSoundEventKeyValue( const char *pName, const char *pKey, CUtlString *pValue ) = 0;
	virtual bool GetSoundEventVsndsAndMaxDuration( const char *pName, CUtlVector<CUtlString> *pOut, float *pInOutMaxDuration ) = 0;
};

#endif // ISOUNDEVENTMANAGER_H
