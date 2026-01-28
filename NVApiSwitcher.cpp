#include <cstdint>
#include <tchar.h>

#include <nvapi.h>

#include <cereal/archives/json.hpp>
#include <cereal/cereal.hpp>

#include <cstdio>
#include <cstdlib>

#include <algorithm>
#include <cwctype>
#include <fstream>
#include <span>
#include <string>
#include <vector>

namespace cereal {
	template<class Archive>
	void serialize(Archive& archive, NV_RESOLUTION& m) {
		archive(m.width, m.height, m.colorDepth);
	}

	template<class Archive>
	void serialize(Archive& archive, NV_POSITION& m) {
		archive(m.x, m.y);
	}

	template<class Archive>
	void serialize(Archive& archive, NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1& m) {
		NvU32 bGDIPrimary = m.bGDIPrimary;
		NvU32 bSLIFocus = m.bSLIFocus;
		NvU32 reserved = m.reserved;

		archive(m.resolution,
			m.colorFormat,
			m.position,
			m.spanningOrientation,
			bGDIPrimary,
			bSLIFocus,
			reserved);

		m.bGDIPrimary = bGDIPrimary;
		m.bSLIFocus = bSLIFocus;
		m.reserved = reserved;
	}

	template<class Archive>
	void serialize(Archive& archive, NV_TIMINGEXT& m) {
		archive(m.flag,
			m.rr,
			m.rrx1k,
			m.aspect,
			m.rep,
			m.status,
			m.name);
	}

	template<class Archive>
	void serialize(Archive& archive, NV_TIMING& m) {
		archive(m.HVisible,
			m.HBorder,
			m.HFrontPorch,
			m.HSyncWidth,
			m.HTotal,
			m.HSyncPol,
			m.VVisible,
			m.VBorder,
			m.VFrontPorch,
			m.VSyncWidth,
			m.VTotal,
			m.VSyncPol,
			m.interlaced,
			m.pclk,
			m.etc);
	}

	template<class Archive>
	void serialize(Archive& archive, _NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_V1& m) {
		NvU32 interlaced = m.interlaced;
		NvU32 primary = m.primary;
		NvU32 reservedBit1 = m.reservedBit1;
		NvU32 disableVirtualModeSupport = m.disableVirtualModeSupport;
		NvU32 isPreferredUnscaledTarget = m.isPreferredUnscaledTarget;
		NvU32 reserved = m.reserved;

		archive(m.version,
			m.rotation,
			m.scaling,
			m.refreshRate1K,
			interlaced,
			primary,
			reservedBit1,
			disableVirtualModeSupport,
			isPreferredUnscaledTarget,
			reserved,
			m.connector,
			m.tvFormat,
			m.timingOverride,
			m.timing);

		m.interlaced = interlaced;
		m.primary = primary;
		m.reservedBit1 = reservedBit1;
		m.disableVirtualModeSupport = disableVirtualModeSupport;
		m.isPreferredUnscaledTarget = isPreferredUnscaledTarget;
		m.reserved = reserved;
	}

	template <class Archive>
	void save(Archive& ar, NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2 const& m) {
		NvU32 detailsCount = (size_t)(m.details != nullptr);
		std::span<NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO> details{ m.details, detailsCount };

		ar(m.displayId, detailsCount, m.targetId);

		for (auto& d : details)
			ar(d);
	}

	template <class Archive>
	void load(Archive& ar, NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2& m) {
		NvU32 detailsCount = 0;

		ar(m.displayId, detailsCount, m.targetId);

		m.details = new NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO[detailsCount];
		std::span<NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO> details{ m.details, detailsCount };

		for (auto& d : details)
			ar(d);
	}

	template <class Archive>
	void save(Archive& ar, NV_DISPLAYCONFIG_PATH_INFO const& m) {
		std::span<NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2> targetInfo{ m.targetInfo, m.targetInfoCount };

		NvU32 sourceModeInfoCount = (size_t)(m.sourceModeInfo != nullptr);
		std::span<NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1> sourceModeInfo{ m.sourceModeInfo, sourceModeInfoCount };

		ptrdiff_t pOSAdapterID = (ptrdiff_t)m.pOSAdapterID;

		ar(m.version,
			m.sourceId,
			m.targetInfoCount,
			sourceModeInfoCount,
			m.IsNonNVIDIAAdapter,
			m.reserved,
			pOSAdapterID);

		for (auto& t : targetInfo)
			ar(t);


		for (auto& s : sourceModeInfo)
			ar(s);
	}

	template <class Archive>
	void load(Archive& ar, NV_DISPLAYCONFIG_PATH_INFO& m) {
		NvU32 sourceModeInfoCount = 0;
		ptrdiff_t pOSAdapterID;
		NvU32 IsNonNVIDIAAdapter = 0;
		NvU32 reserved = 0;

		ar(m.version,
			m.sourceId,
			m.targetInfoCount,
			sourceModeInfoCount,
			IsNonNVIDIAAdapter,
			reserved,
			pOSAdapterID);

		m.IsNonNVIDIAAdapter = IsNonNVIDIAAdapter;
		m.pOSAdapterID = (void*)pOSAdapterID;
		m.reserved = reserved;

		m.targetInfo = new NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2[m.targetInfoCount];
		m.sourceModeInfo = new NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1[sourceModeInfoCount];

		std::span<NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2> targetInfo{ m.targetInfo, m.targetInfoCount };
		std::span<NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1> sourceModeInfo{ m.sourceModeInfo, sourceModeInfoCount };

		for (auto& t : targetInfo)
			ar(t);


		for (auto& s : sourceModeInfo)
			ar(s);
	}

	template <class Archive>
	void save(Archive& ar, std::span<NV_DISPLAYCONFIG_PATH_INFO> const& m) {
		ar(m.size());

		for (auto& e : m)
			ar(e);
	}

	template <class Archive>
	void load(Archive& ar, std::span<NV_DISPLAYCONFIG_PATH_INFO>& m) {
		std::size_t entries = 0;
		ar(entries);

		NV_DISPLAYCONFIG_PATH_INFO* paths = new NV_DISPLAYCONFIG_PATH_INFO[entries];

		m = std::span<NV_DISPLAYCONFIG_PATH_INFO>{ paths , entries };

		for (auto& e : m)
			ar(e);
	}
}

// This function is used to do the NvAPI_DISP_GetDisplayConfig to get the current state of the system
NvAPI_Status AllocateAndGetDisplayConfig(NvU32* pathInfoCount, NV_DISPLAYCONFIG_PATH_INFO** pPathInfo)
{
	NvAPI_Status ret;

	// Retrieve the display path information
	NvU32 pathCount = 0;
	NV_DISPLAYCONFIG_PATH_INFO* pathInfo = NULL;

	ret = NvAPI_DISP_GetDisplayConfig(&pathCount, NULL);
	if (ret != NVAPI_OK)    return ret;

	pathInfo = (NV_DISPLAYCONFIG_PATH_INFO*)malloc(pathCount * sizeof(NV_DISPLAYCONFIG_PATH_INFO));
	if (!pathInfo)
	{
		return NVAPI_OUT_OF_MEMORY;
	}

	memset(pathInfo, 0, pathCount * sizeof(NV_DISPLAYCONFIG_PATH_INFO));
	for (NvU32 i = 0; i < pathCount; i++)
	{
		pathInfo[i].version = NV_DISPLAYCONFIG_PATH_INFO_VER;
	}

	// Retrieve the targetInfo counts
	ret = NvAPI_DISP_GetDisplayConfig(&pathCount, pathInfo);
	if (ret != NVAPI_OK)
	{
		return ret;
	}

	for (NvU32 i = 0; i < pathCount; i++)
	{
		// Allocate the source mode info

		if (pathInfo[i].version == NV_DISPLAYCONFIG_PATH_INFO_VER1 || pathInfo[i].version == NV_DISPLAYCONFIG_PATH_INFO_VER2)
		{
			pathInfo[i].sourceModeInfo = (NV_DISPLAYCONFIG_SOURCE_MODE_INFO*)malloc(sizeof(NV_DISPLAYCONFIG_SOURCE_MODE_INFO));
		}
		else
		{

#ifdef NV_DISPLAYCONFIG_PATH_INFO_VER3
			pathInfo[i].sourceModeInfo = (NV_DISPLAYCONFIG_SOURCE_MODE_INFO*)malloc(pathInfo[i].sourceModeInfoCount * sizeof(NV_DISPLAYCONFIG_SOURCE_MODE_INFO));
#endif

		}
		if (pathInfo[i].sourceModeInfo == NULL)
		{
			return NVAPI_OUT_OF_MEMORY;
		}
		memset(pathInfo[i].sourceModeInfo, 0, sizeof(NV_DISPLAYCONFIG_SOURCE_MODE_INFO));

		// Allocate the target array
		pathInfo[i].targetInfo = (NV_DISPLAYCONFIG_PATH_TARGET_INFO*)malloc(pathInfo[i].targetInfoCount * sizeof(NV_DISPLAYCONFIG_PATH_TARGET_INFO));
		if (pathInfo[i].targetInfo == NULL)
		{
			return NVAPI_OUT_OF_MEMORY;
		}
		// Allocate the target details
		memset(pathInfo[i].targetInfo, 0, pathInfo[i].targetInfoCount * sizeof(NV_DISPLAYCONFIG_PATH_TARGET_INFO));
		for (NvU32 j = 0; j < pathInfo[i].targetInfoCount; j++)
		{
			pathInfo[i].targetInfo[j].details = (NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO*)malloc(sizeof(NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO));
			memset(pathInfo[i].targetInfo[j].details, 0, sizeof(NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO));
			pathInfo[i].targetInfo[j].details->version = NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_VER;
		}
	}

	// Retrieve the full path info
	ret = NvAPI_DISP_GetDisplayConfig(&pathCount, pathInfo);
	if (ret != NVAPI_OK)
	{
		return ret;
	}

	*pathInfoCount = pathCount;
	*pPathInfo = pathInfo;
	return NVAPI_OK;
}

static void Die(const char* where, NvAPI_Status s) {
	NvAPI_ShortString msg{};
	NvAPI_GetErrorMessage(s, msg);
	std::fprintf(stderr, "%s failed: %s\n", where, msg);
	std::exit(1);
}

void save(const std::wstring& filename) {
	NvAPI_Status s = NvAPI_Initialize();
	if (s != NVAPI_OK) {
		Die("NvAPI_Initialize", s);
	}

	NV_DISPLAYCONFIG_PATH_INFO* pathInfo = NULL;
	NvU32 pathCount = 0;
	s = AllocateAndGetDisplayConfig(&pathCount, &pathInfo);
	if (s != NVAPI_OK)
	{
		Die("AllocateAndGetDisplayConfig", s);
	}

	std::span<NV_DISPLAYCONFIG_PATH_INFO> pathInfoSpan{ pathInfo, pathCount };

	std::ofstream file{ filename, std::ios::trunc | std::ios::binary };
	if(!file) {
		Die("Cannot write to file", NVAPI_ERROR);
	}

	cereal::JSONOutputArchive archive{ file };
	archive(pathInfoSpan);

	NvAPI_Unload();
}

void load(const std::wstring& filename) {
	NvAPI_Status s = NvAPI_Initialize();
	if (s != NVAPI_OK) {
		Die("NvAPI_Initialize", s);
	}

	NV_DISPLAYCONFIG_PATH_INFO* pathInfo = NULL;
	NvU32 pathCount = 0;

	std::span<NV_DISPLAYCONFIG_PATH_INFO> pathInfoSpan{ pathInfo, pathCount };

	std::ifstream file{ filename, std::ios::binary };
	if (!file) {
		Die("Cannot read from file", NVAPI_ERROR);
	}

	cereal::JSONInputArchive archive{ file };
	archive(pathInfoSpan);

	s = NvAPI_DISP_SetDisplayConfig((NvU32)pathInfoSpan.size(), pathInfoSpan.data(), 0);
	if (s != NVAPI_OK) {
		Die("NvAPI_DISP_SetDisplayConfig", s);
	}

	NvAPI_Unload();
}

std::wstring to_lower(std::wstring s) {
	std::transform(s.begin(), s.end(), s.begin(),
		[](wchar_t ch) { return std::towlower(ch); });
	return s;
}

int wmain(int argc, wchar_t** argv) {
	if (argc < 3) {
		std::fwprintf(stderr, L"Usage: %ls </load | /save> <filename>\n", argv[0]);
		return 2;
	}

	const std::wstring operation(to_lower(argv[1]));
	const std::wstring filename(argv[2]);

	if (operation == L"/load") {
		load(filename);
	}
	else if (operation == L"/save"){
		save(filename);
	} else {
		std::fwprintf(stderr, L"Usage: %ls </load | /save> <filename>\n", argv[0]);
		return 2;
	}

	return 0;
}
