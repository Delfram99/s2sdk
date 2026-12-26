#ifndef ISOUNDOPSYSTEM_H
#define ISOUNDOPSYSTEM_H

#ifdef _WIN32
#pragma once
#endif

#include <appframework/iappsystem.h>
#include <tier0/basetypes.h>
#include <tier0/utlstringtoken.h>
#include <tier0/utlsymbol.h>
#include <tier0/utlvector.h>

#include <soundsystem/isoundeventmanager.h>

class CSosOperatorStack;

// Identifies a running soundevent or soundevent stack.
class SoundEventGuid_t
{
public:
	SoundEventGuid_t( uint32 nGuid = 0 ) : m_nGuid( nGuid ) {}

	uint32 GetValue() const { return m_nGuid; }

private:
	uint32 m_nGuid;
};

// void * parameters and return values point to structures that are not declared here.
abstract_class ISoundOpSystem : public IAppSystem, public ISoundEventManager
{
public:
	virtual SoundEventGuid_t StartSoundEvent( const char *pName, int nSourceEntityIndex, bool bUseVoiceLayer1 ) = 0;
	virtual SoundEventGuid_t StartSoundEvent( const char *pName, void *pInfo ) = 0;
	virtual SoundEventGuid_t StartSoundEvent( void *pInfo ) = 0;
	virtual SoundEventGuid_t StartStack( const char *pName, int nSourceEntityIndex, bool bUseVoiceLayer1 ) = 0;

	virtual void QueueStopSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool StopSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool StopSoundEvent( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool StopSoundEvent( const char *pName, int nSourceEntityIndex ) = 0;
	virtual bool PauseAndStopSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual void StopSoundEventsByVoiceLayer( int8 nVoiceLayer ) = 0;
	virtual void StopAllSoundEvents( bool bStopAllSounds ) = 0;
	virtual bool PauseSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool PauseSoundEvents( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool PauseSoundEvents( const char *pName, int nSourceEntityIndex ) = 0;
	virtual void PauseSoundEventsByVoiceLayer( uint8 nVoiceLayer, uint8 nExcludedVoiceLayer ) = 0;
	virtual bool UnpauseSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool UnpauseSoundEvents( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool UnpauseSoundEvents( const char *pName, int nSourceEntityIndex ) = 0;
	virtual void UnpauseAllSoundEvents() = 0;
	virtual CSosOperatorStack *GetStack( uint32 nStackHash ) = 0;
	virtual void *GetStackInfo( uint32 nStackHash ) = 0;
	virtual bool SetSoundEventField( SoundEventGuid_t guid, CUtlStringToken nFieldToken, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetSoundEventFields( SoundEventGuid_t guid, const void *pFields, int nBytes ) = 0;
	virtual bool SetSoundEventFieldByName( SoundEventGuid_t guid, const char *pFieldName, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetLibraryStackField( uint32 nStackHash, CUtlStringToken nFieldToken, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetLibraryStackFields( uint32 nStackHash, const void *pFields, int nBytes ) = 0;
	virtual bool SetLibraryStackField( const char *pStackName, const char *pPrefix, const char *pFieldName, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetLibraryStackFieldByName( const char *pStackName, const char *pFieldName, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool GetStackField( const uint32 *pStackAndField, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackField( uint32 nStackHash, CUtlStringToken nFieldToken, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackField( const char *pStackName, const char *pPrefix, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackFieldByName( const char *pStackName, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual uint8 GetStackFieldType( const char *pStackName, const char *pPrefix, const char *pFieldName ) = 0;
	virtual CUtlStringToken GetFieldToken( const char *pPrefix, const char *pFieldName ) = 0;
	virtual CUtlStringToken GetFieldTokenByName( const char *pFieldName ) = 0;
	virtual uint32 GetStackHash( const char *pStackName ) = 0;
	virtual int GetSoundEventState( SoundEventGuid_t guid ) = 0;
	virtual bool HasSoundEventGuid( SoundEventGuid_t guid ) = 0;
	virtual bool IsSoundEventStopping( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventElapsedTime( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventVoiceElapsedTime( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventVoiceSeekTime( SoundEventGuid_t guid ) = 0;
	virtual void GetSoundEventPublicFieldNames( const char *pName, CUtlVector<const char *> *pOut ) = 0;
	virtual bool CanSetStackField( uint32 nStackHash, CUtlStringToken nFieldToken, const CSosFieldData &data, int *pElementCount ) = 0;
	virtual bool CanSetStackField( uint32 nStackHash, const char *pPrefix, const char *pFieldName, const CSosFieldData &data, int *pElementCount ) = 0;
	virtual uint32 GetFieldBaseType( uint8 nType ) = 0;
	virtual int GetFieldTypeSize( uint8 nType ) = 0;
	virtual int GetFieldTypeElementCount( uint8 nType ) = 0;
	virtual CSosFieldData *CreateFieldDataFromKV3( KeyValues3 *pKeyValues3 ) = 0;
	virtual CSosFieldData *CreateFieldDataFromString( uint32 nSoundEventHash, const char *pFieldName, const char *pValue ) = 0;
	virtual CSosFieldData *CreateFieldDataFromString( const char *pName, const char *pFieldName, const char *pValue ) = 0;
	virtual CSosFieldData *CreateFieldData( uint8 nType, const void *pData ) = 0;
	virtual UtlSymId_t AddSymbol( const char *pString ) = 0;
	virtual UtlSymId_t FindSymbol( const char *pString ) = 0;
	virtual const char *GetSymbolString( UtlSymId_t nSymbol ) = 0;
	virtual bool IsValidStack( uint32 nStackHash ) = 0;
	virtual uint16 GetNextSeed() = 0;
	virtual const char *GetSoundEventNameByGuid( SoundEventGuid_t guid ) = 0;
	virtual int SelectArrayElementIndex( void *pStack, uint8 *pState, int nMode, int nMaxIndex, void *pWeights ) = 0;
	virtual const char *GetSoundEventGroupName( int8 nIndex ) = 0;
	virtual void GetSoundEventGuids( CUtlVector<SoundEventGuid_t> *pOut ) = 0;
	virtual bool IsToolsDetailedDebugging() = 0;
	virtual void SetToolsDetailedDebugging( bool bEnabled ) = 0;
	virtual void *GetSoundEventDebugInfo( uint32 nGuid ) = 0;
	virtual void SetRetainedSoundEventDebugGuid( SoundEventGuid_t guid ) = 0;
	virtual uint32 AddVsndSymbol( const char *pString ) = 0;
	virtual bool ConvertStackKVToKV3( KeyValues *pKeyValues, KeyValues3 *pKeyValues3 ) = 0;
	virtual bool ConvertStackKV3ToKV( KeyValues3 *pKeyValues3, KeyValues *pKeyValues ) = 0;
	virtual void WriteStackFieldsToKV3( uint32 nStackHash, KeyValues3 *pKeyValues3 ) = 0;
	virtual void ReadStackFieldsFromKV3( uint32 nStackHash, KeyValues3 *pKeyValues3 ) = 0;
	virtual void RegisterSoundEventListener( void *pListener ) = 0;
	virtual void UnregisterSoundEventListener( void *pListener ) = 0;
	virtual const char *GetStackFieldName( SoundEventGuid_t guid, CUtlStringToken nFieldToken ) = 0;
	virtual const char *GetStackFieldName( uint32 nStackHash, CUtlStringToken nFieldToken ) = 0;
	virtual const char *GetStackName( uint32 nStackHash ) = 0;
	virtual CEntityIndex GetSoundEventSourceEntityIndex( SoundEventGuid_t guid ) = 0;
	virtual bool GetSoundEventField( SoundEventGuid_t guid, CUtlStringToken nFieldToken, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetSoundEventFieldByName( SoundEventGuid_t guid, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual uint16 GetSoundEventSeed( SoundEventGuid_t guid ) = 0;
	virtual int8 GetSoundEventVoiceLayer( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken GetSoundEventParentGuid( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken GetSoundEventAncestorGuid( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken GetSoundEventVoiceId( SoundEventGuid_t guid ) = 0;
	virtual uint32 GetSoundEventNameListCount( uint32 **ppNameList ) = 0;
	virtual const char *GetSoundEventNameListEntry( void *pNameListSlot, int nIndex ) = 0;
	virtual void GetSoundEventFieldNamesByType( const char *pName, CUtlVector<const char *> *pOut, uint8 nType ) = 0;
	virtual void BlockSoundEventStartsForUpdates( int nUpdates ) = 0;
	virtual void Lock() = 0;
	virtual void Unlock() = 0;
	virtual void ParseStackKV3ForErrors( KeyValues3 *pKeyValues3, void *pDiagnostics ) = 0;
};

#endif // ISOUNDOPSYSTEM_H
