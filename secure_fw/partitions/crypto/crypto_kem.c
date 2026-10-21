/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "tfm_mbedcrypto_include.h"
#include "tfm_crypto_api.h"
#include "tfm_crypto_defs.h"
#include "crypto_library.h"

#if CRYPTO_KEM_MODULE_ENABLED
psa_status_t tfm_crypto_kem_interface(
    psa_invec in_vec[],
    size_t in_len,
    psa_outvec out_vec[],
    size_t out_len,
    struct tfm_crypto_key_id_s *encoded_key)
{
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;
    psa_key_attributes_t server_attributes = PSA_KEY_ATTRIBUTES_INIT;
    tfm_crypto_library_key_id_t source_key = tfm_crypto_library_key_id_init(
        encoded_key->owner, encoded_key->key_id);
    tfm_crypto_library_key_id_t output_key =
        tfm_crypto_library_key_id_init_default();
    psa_status_t status;

    switch (iov->function_id) {
    case TFM_CRYPTO_ENCAPSULATE_SID:
    {
        psa_key_id_t *client_output_key = out_vec[1].base;

        if ((in_len != 2u) || (out_len != 2u) ||
            (in_vec[1].base == NULL) ||
            (in_vec[1].len != (sizeof(server_attributes) -
                               TFM_CRYPTO_KEY_ATTR_OFFSET_CLIENT_SERVER)) ||
            (out_vec[0].base == NULL) ||
            (out_vec[1].base == NULL) ||
            (out_vec[1].len != sizeof(*client_output_key))) {
            return PSA_ERROR_PROGRAMMER_ERROR;
        }
        *client_output_key = PSA_KEY_ID_NULL;
        memcpy(&server_attributes, in_vec[1].base, in_vec[1].len);
        tfm_crypto_library_get_library_key_id_set_owner(encoded_key->owner,
                                                        &server_attributes);
        status = psa_encapsulate(source_key, iov->alg, &server_attributes,
                                 &output_key, out_vec[0].base, out_vec[0].len,
                                 &out_vec[0].len);
        if (status != PSA_SUCCESS) {
            out_vec[0].len = 0;
            return status;
        }
        *client_output_key = CRYPTO_LIBRARY_GET_KEY_ID(output_key);
        break;
    }

    case TFM_CRYPTO_DECAPSULATE_SID:
    {
        psa_key_id_t *client_output_key = out_vec[0].base;

        if ((in_len != 3u) || (out_len != 1u) ||
            (in_vec[1].base == NULL) ||
            (in_vec[2].base == NULL) ||
            (in_vec[2].len != (sizeof(server_attributes) -
                               TFM_CRYPTO_KEY_ATTR_OFFSET_CLIENT_SERVER)) ||
            (out_vec[0].base == NULL) ||
            (out_vec[0].len != sizeof(*client_output_key))) {
            return PSA_ERROR_PROGRAMMER_ERROR;
        }
        *client_output_key = PSA_KEY_ID_NULL;
        memcpy(&server_attributes, in_vec[2].base, in_vec[2].len);
        tfm_crypto_library_get_library_key_id_set_owner(encoded_key->owner,
                                                        &server_attributes);
        status = psa_decapsulate(source_key, iov->alg, in_vec[1].base,
                                 in_vec[1].len, &server_attributes,
                                 &output_key);
        if (status != PSA_SUCCESS) {
            return status;
        }
        *client_output_key = CRYPTO_LIBRARY_GET_KEY_ID(output_key);
        break;
    }

    default:
        return PSA_ERROR_NOT_SUPPORTED;
    }

    return PSA_SUCCESS;
}
#else /* CRYPTO_KEM_MODULE_ENABLED */
psa_status_t tfm_crypto_kem_interface(
    psa_invec in_vec[],
    size_t in_len,
    psa_outvec out_vec[],
    size_t out_len,
    struct tfm_crypto_key_id_s *encoded_key)
{
    (void)in_vec;
    (void)in_len;
    (void)out_vec;
    (void)out_len;
    (void)encoded_key;
    return PSA_ERROR_NOT_SUPPORTED;
}
#endif /* CRYPTO_KEM_MODULE_ENABLED */
