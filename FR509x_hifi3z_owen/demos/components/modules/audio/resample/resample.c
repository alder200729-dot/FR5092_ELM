#include "resample.h"
#include "ds_48000_44100.h"
#include "ds_48000_16000.h"
#include "ds_64000_32000.h"
#include "ds_32000_16000.h"
#include "ds_16000_8000.h"
#include "ds_44100_16000.h"

#include "us_8000_16000.h"
#include "us_8000_16000_cvsd.h"
#include "us_16000_32000.h"
#include "us_32000_64000.h"

void *resample_init(enum resample_type type, uint8_t channels)
{
    struct resample_handle *handle = resample_alloc(sizeof(struct resample_handle));

    switch(type) {
    case RESAMPLE_TYPE_D_48000_44100:
        handle->itf = ds_48000_44100_get_itf();
        break;
    case RESAMPLE_TYPE_D_48000_16000:
        handle->itf = ds_48000_16000_get_itf();
        break;
    case RESAMPLE_TYPE_D_64000_32000:
        handle->itf = ds_64000_32000_get_itf();
        break;
    case RESAMPLE_TYPE_D_32000_16000:
        handle->itf = ds_32000_16000_get_itf();
        break;
    case RESAMPLE_TYPE_D_16000_8000:
        handle->itf = ds_16000_8000_get_itf();
        break;
    case RESAMPLE_TYPE_D_44100_16000:
        handle->itf = ds_44100_16000_get_itf();
        break;
    case RESAMPLE_TYPE_U_8000_16000:
        handle->itf = us_8000_16000_get_itf();
        break;
    case RESAMPLE_TYPE_U_8000_16000_CVSD:
        handle->itf = us_8000_16000_cvsd_get_itf();
        break;
    case RESAMPLE_TYPE_U_16000_32000:
        handle->itf = us_16000_32000_get_itf();
        break;
    case RESAMPLE_TYPE_U_32000_64000:
        handle->itf = us_32000_64000_get_itf();
        break;

    default:
        resample_free(handle);
        return NULL;
    }
    handle->env = handle->itf->init(channels);

    return handle;
}

void resample_destroy(struct resample_handle *handle)
{
    handle->itf->destroy(handle->env);
    resample_free(handle);
}

void resample_exec(struct resample_handle *handle, const uint8_t *indata, uint32_t *insize, uint8_t **out_buf, uint32_t *out_length)
{
    handle->itf->exec(handle->env, indata, insize, out_buf, out_length);
}
