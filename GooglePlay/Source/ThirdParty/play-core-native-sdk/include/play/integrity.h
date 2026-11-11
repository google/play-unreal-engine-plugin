// Copyright 2021 Google LLC
//
// The Play Core Native SDK is licensed to you under the Play Core Software
// Development Kit Terms of Service -
// https://developer.android.com/guide/playcore/license.
// By using the Play Core Native SDK, you agree to the Play Core Software
// Development Kit Terms of Service.

#ifndef PLAY_INTEGRITY_H_
#define PLAY_INTEGRITY_H_

#include <jni.h>
#include <stdint.h>

#include <set>

#ifdef __cplusplus
extern "C" {
#endif

/// @defgroup integrity Play Integrity API
/// Native Play Integrity API
/// @{

/// Errors that can be encountered while using the integrity API.
enum IntegrityErrorCode {
  /// No error has occurred.
  INTEGRITY_NO_ERROR = 0,

  /// Integrity API is not available.
  ///
  /// Integrity API is not enabled, or the Play Store version might be old.
  /// Recommended actions:
  /// * Make sure that Integrity API is enabled in Google Play Console.
  /// * Ask the user to update Play Store.
  INTEGRITY_API_NOT_AVAILABLE = -1,

  /// No Play Store app is found on device or not official version is installed.
  ///
  /// Ask the user to install an official and recent version of Play Store.
  INTEGRITY_PLAY_STORE_NOT_FOUND = -2,

  /// No available network is found.
  ///
  /// Ask the user to check for a connection.
  INTEGRITY_NETWORK_ERROR = -3,

  /// No Play Store account is found on device. Note that the Play Integrity API
  /// now supports unauthenticated requests. This error code is used only for
  /// older Play Store versions that lack support.
  ///
  /// Ask the user to authenticate in Play Store.
  INTEGRITY_PLAY_STORE_ACCOUNT_NOT_FOUND = -4,

  /// The calling app is not installed.
  ///
  /// Something is wrong (possibly an attack). Non-actionable.
  INTEGRITY_APP_NOT_INSTALLED = -5,

  /// Play Services is not available or version is too old.
  ///
  /// Ask the user to Install or Update Play Services.
  INTEGRITY_PLAY_SERVICES_NOT_FOUND = -6,

  /// The calling app UID (user id) does not match the one from Package Manager.
  ///
  /// Something is wrong (possibly an attack). Non-actionable.
  INTEGRITY_APP_UID_MISMATCH = -7,

  /// The calling app has made too many requests to the API and has been
  /// throttled, or your app has exceeded its daily request quota.
  ///
  /// Retry with an exponential backoff. Request an increase to your daily
  /// request quota if you're at your daily request limit.
  INTEGRITY_TOO_MANY_REQUESTS = -8,

  /// Binding to the service in the Play Store has failed. This can be due to
  /// having an old Play Store version installed on the device.
  ///
  /// Ask the user to update Play Store.
  INTEGRITY_CANNOT_BIND_TO_SERVICE = -9,

  /// Nonce length is too short. The nonce must be a minimum of 16 bytes (before
  /// Base64 encoding) to allow for a better security.
  ///
  /// Retry with a longer nonce.
  INTEGRITY_NONCE_TOO_SHORT = -10,

  /// Nonce length is too long. The nonce must be less than 500 bytes before
  /// Base64 encoding.
  ///
  /// Retry with a shorter nonce.
  INTEGRITY_NONCE_TOO_LONG = -11,

  /// Unknown internal Google server error.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  INTEGRITY_GOOGLE_SERVER_UNAVAILABLE = -12,

  /// Nonce is not encoded as a Base64 web-safe no-wrap string.
  ///
  /// Retry with correct nonce format.
  INTEGRITY_NONCE_IS_NOT_BASE64 = -13,

  /// The Play Store needs to be updated.
  ///
  /// Ask the user to update the Google Play Store.
  INTEGRITY_PLAY_STORE_VERSION_OUTDATED = -14,

  /// Play Services needs to be updated.
  ///
  /// Ask the user to update Google Play Services.
  INTEGRITY_PLAY_SERVICES_VERSION_OUTDATED = -15,

  /// The provided cloud project number is invalid.
  ///
  /// Use the cloud project number which can be found in Project info in your
  /// Google Cloud Console for the cloud project where Play Integrity API is
  /// enabled.
  INTEGRITY_CLOUD_PROJECT_NUMBER_IS_INVALID = -16,

  /// There was a transient error in the client device.
  ///
  /// Introduced in Play Core Java library version 1.1.0 (prior versions
  /// returned a token with empty Device Integrity Verdict). If the error
  /// persists after a few retries, you should assume that the device has failed
  /// integrity checks and act accordingly.
  INTEGRITY_CLIENT_TRANSIENT_ERROR = -17,

  /// Unknown internal error.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  INTEGRITY_INTERNAL_ERROR = -100,

  /// IntegrityManager is not initialized.
  ///
  /// Call IntegrityManager_init() first.
  INTEGRITY_INITIALIZATION_NEEDED = -101,

  /// There was an error initializing the Integrity API.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  INTEGRITY_INITIALIZATION_FAILED = -102,

  /// Invalid argument passed to the Integrity API.
  ///
  /// Retry with correct argument.
  INTEGRITY_INVALID_ARGUMENT = -103,
};

/// Errors that can be encountered while using the standard integrity API.
enum StandardIntegrityErrorCode {
  STANDARD_INTEGRITY_NO_ERROR = 0,

  /// Standard Integrity API is not available.
  ///
  /// Standard Integrity API is not enabled, or the Play Store version might be
  /// old. Recommended actions:
  /// * Make sure to be allowlisted to use Standard Integrity API.
  /// * Make sure that Integrity API is enabled in Google Play Console.
  /// * Ask the user to update Play Store.
  STANDARD_INTEGRITY_API_NOT_AVAILABLE = -1,

  /// No Play Store app is found on device or not official version is installed.
  ///
  /// Ask the user to install an official and recent version of Play Store.
  STANDARD_INTEGRITY_PLAY_STORE_NOT_FOUND = -2,

  /// No available network is found.
  ///
  /// Ask the user to check for a connection.
  STANDARD_INTEGRITY_NETWORK_ERROR = -3,

  /// The calling app is not installed.
  ///
  /// Something is wrong (possibly an attack). Non-actionable.
  STANDARD_INTEGRITY_APP_NOT_INSTALLED = -5,

  /// Play Services is not available or version is too old.
  ///
  /// Ask the user to Install or Update Play Services.
  STANDARD_INTEGRITY_PLAY_SERVICES_NOT_FOUND = -6,

  /// The calling app UID (user id) does not match the one from Package Manager.
  ///
  /// Something is wrong (possibly an attack). Non-actionable.
  STANDARD_INTEGRITY_APP_UID_MISMATCH = -7,

  /// The calling app has made too many requests to the API and has been
  /// throttled, or your app has exceeded its daily request quota.
  ///
  /// Retry with an exponential backoff. Request an increase to your daily
  /// request quota if you're at your daily request limit.
  STANDARD_INTEGRITY_TOO_MANY_REQUESTS = -8,

  /// Binding to the service in the Play Store has failed. This can be due to
  /// having an old Play Store version installed on the device or device memory
  /// is overloaded.
  ///
  /// Ask the user to update Play Store.
  /// Retry with an exponential backoff.
  STANDARD_INTEGRITY_CANNOT_BIND_TO_SERVICE = -9,

  /// Unknown internal Google server error.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  STANDARD_INTEGRITY_GOOGLE_SERVER_UNAVAILABLE = -12,

  /// The Play Store needs to be updated.
  ///
  /// Ask the user to update the Google Play Store.
  STANDARD_INTEGRITY_PLAY_STORE_VERSION_OUTDATED = -14,

  /// Play Services needs to be updated.
  ///
  /// Ask the user to update Google Play Services.
  STANDARD_INTEGRITY_PLAY_SERVICES_VERSION_OUTDATED = -15,

  /// The provided cloud project number is invalid.
  ///
  /// Use the cloud project number which can be found in Project info in your
  /// Google Cloud Console for the cloud project where Play Integrity API is
  /// enabled.
  CLOUD_PROJECT_NUMBER_IS_INVALID = -16,

  /// The provided request hash is too long. The request hash length must be
  /// less than 500 bytes.
  ///
  /// Retry with a shorter request hash.
  STANDARD_REQUEST_HASH_TOO_LONG = -17,

  /// There was a transient error in the client device.
  ///
  /// Retry with an exponential backoff.
  ///
  /// If the error persists after a few retries, you should assume that the
  /// device has failed integrity checks and act accordingly.
  STANDARD_CLIENT_TRANSIENT_ERROR = -18,

  /// The StandardIntegrityTokenProvider is invalid (e.g. it is outdated). This
  /// error can only be returned for StandardIntegrityTokenProvider_request().
  ///
  /// Request a new integrity token provider by calling
  /// StandardIntegrityManager_prepareIntegrityToken().
  STANDARD_INTEGRITY_TOKEN_PROVIDER_INVALID = -19,

  /// Unknown internal error.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  STANDARD_INTEGRITY_INTERNAL_ERROR = -100,

  /// StandardIntegrityManager is not initialized.
  ///
  /// Call StandardIntegrityManager_init() first.
  STANDARD_INTEGRITY_INITIALIZATION_NEEDED = -101,

  /// There was an error initializing the Standard Integrity API.
  ///
  /// Retry with an exponential backoff. Consider filing a bug if fails
  /// consistently.
  STANDARD_INTEGRITY_INITIALIZATION_FAILED = -102,

  /// Invalid argument passed to the Standard Integrity API.
  ///
  /// Retry with correct argument.
  STANDARD_INTEGRITY_INVALID_ARGUMENT = -103,
};

/// Status returned when requesting integrity tokens/providers.
enum IntegrityResponseStatus {
  /// The response status is unknown.
  INTEGRITY_RESPONSE_UNKNOWN = 0,

  /// Waiting for asynchronous operation to finish.
  INTEGRITY_RESPONSE_PENDING = 1,

  /// The asynchronous operation has finished.
  INTEGRITY_RESPONSE_COMPLETED = 2,
};

/// Status returned when showing the integrity dialog.
enum IntegrityDialogResponseCode {
  // The response code is unknown, for example because the dialog is still being
  // shown.
  INTEGRITY_DIALOG_RESPONSE_UNKNOWN = -100,

  // The Integrity Dialog is unavailable.
  INTEGRITY_DIALOG_UNAVAILABLE = 0,

  // An error occurred when trying to show the Integrity Dialog.
  INTEGRITY_DIALOG_FAILED = 1,

  // The user was shown the Integrity Dialog, but did not interact with it.
  INTEGRITY_DIALOG_CANCELLED = 2,

  // The user was shown the Integrity Dialog, and successfully interacted with
  // it.
  INTEGRITY_DIALOG_SUCCESSFUL = 3,
};

/// An opaque struct used to provide information about an integrity token
/// request.
typedef struct IntegrityTokenRequest_ IntegrityTokenRequest;

/// An opaque struct used to access information about an integrity token
/// response.
typedef struct IntegrityTokenResponse_ IntegrityTokenResponse;

/// An opaque struct used to provide information about an integrity dialog
/// request.
typedef struct IntegrityDialogRequest_ IntegrityDialogRequest;

/// An opaque struct used to access information about an integrity dialog
/// response.
typedef struct IntegrityDialogResponse_ IntegrityDialogResponse;

/// An opaque struct used to represent a prepare integrity token request.
typedef struct PrepareIntegrityTokenRequest_ PrepareIntegrityTokenRequest;

/// An opaque struct used to represent a standard integrity token provider.
typedef struct StandardIntegrityTokenProvider_ StandardIntegrityTokenProvider;

/// An opaque struct used to represent a standard integrity token request.
typedef struct StandardIntegrityTokenRequest_ StandardIntegrityTokenRequest;

/// An opaque struct used to represent a standard integrity token response.
typedef struct StandardIntegrityToken_ StandardIntegrityToken;

/// An opaque struct used to represent a standard integrity dialog request.
typedef struct StandardIntegrityDialogRequest_ StandardIntegrityDialogRequest;

/// An opaque struct used to represent a standard integrity dialog response.
typedef struct StandardIntegrityDialogResponse_ StandardIntegrityDialogResponse;

/// Initialize the Play Integrity API, making the other functions available to
/// call.
///
/// In case of failure the Play Integrity API is unavailable, and there will be
/// an error in logcat. The most common reason for failure is that the PlayCore
/// AAR is missing or some of its classes/methods weren't retained by ProGuard.
/// @param jvm The app's single JavaVM, for example  from ANativeActivity's "vm"
/// field.
/// @param android_context An Android Context, for example  from
/// ANativeActivity's "clazz" field.
/// @return INTEGRITY_NO_ERROR if initialization succeeded, or an error if
/// failed.
/// @see IntegrityManager_destroy
IntegrityErrorCode IntegrityManager_init(JavaVM* jvm, jobject android_context);

/// Frees up memory allocated for the Integrity API. Does nothing if
/// IntegrityManager_init() hasn't been called.
void IntegrityManager_destroy();

/// Starts an asynchronous operation to obtain a Play Integrity API token.
///
/// For an ongoing asynchronous operation, use
/// IntegrityTokenResponse_getStatus() to poll for the status of the
/// IntegrityTokenResponse. When the status reaches
/// INTEGRITY_RESPONSE_COMPLETED with INTEGRITY_NO_ERROR, use
/// IntegrityTokenResponse_getToken() to acquire the resulting token.
///
/// @param request The request containing the nonce.
/// @param out_response An out parameter for receiving the result.
/// @return INTEGRITY_NO_ERROR if the request started successfully,
/// corresponding error if failed.
/// @see IntegrityTokenResponse_destroy
IntegrityErrorCode IntegrityManager_requestIntegrityToken(
    IntegrityTokenRequest* request, IntegrityTokenResponse** out_response);

/// Initiates an asynchronous operation to show a dialog to the user.
///
/// Use IntegrityDialogResponse_getResponseCode() with the returned
/// `out_response` object to poll for the final result of the operation.
///
/// @param request The IntegrityDialogRequest which contains all the information
/// required to show the dialog.
/// @param out_response An out parameter for receiving the result.
/// @return INTEGRITY_NO_ERROR if the request started successfully,
/// corresponding error if failed.
/// @see IntegrityDialogResponse_destroy
IntegrityErrorCode IntegrityManager_showDialog(
    IntegrityDialogRequest* request, IntegrityDialogResponse** out_response);

/// Gets the status of an ongoing IntegrityManager_requestIntegrityToken()
/// asynchronous operation.
///
/// This function can be used to poll for the completion of a call to
/// IntegrityManager_requestIntegrityToken(). This function does not make any
/// JNI calls and can be called every frame.
///
/// @param response The IntegrityTokenResponse for which to get status.
/// @param out_status An out parameter for receiving the
/// IntegrityResponseStatus.
/// @return An IntegrityErrorCode indicating the error associated with the given
/// IntegrityTokenResponse.
IntegrityErrorCode IntegrityTokenResponse_getStatus(
    IntegrityTokenResponse* response, IntegrityResponseStatus* out_status);

/// Gets the token retrieved by a successful
/// IntegrityManager_requestIntegrityToken() asynchronous operation, returns
/// null pointer otherwise.
///
/// <p>The JSON payload is signed and encrypted as a nested JWT, that is <a
/// href="https://tools.ietf.org/html/rfc7516">JWE</a> of <a
/// href="https://tools.ietf.org/html/rfc7515">JWS</a>.
///
/// <p>JWE uses <a
/// href="https://tools.ietf.org/html/rfc7518#section-4.4">A256KW</a> as a key
/// wrapping algorithm and <a
/// href="https://tools.ietf.org/html/rfc7518#section-5.3">A256GCM</a> as a
/// content encryption algorithm. JWS uses <a
/// href="https://tools.ietf.org/html/rfc7518#section-3.4">ES256</a> as a
/// signing algorithm.
///
/// <p>All decryption and verification should be done within a secure server
/// environment. Do not decrypt or verify the received token from within the
/// client app. In particular, never expose any decryption keys to the client
/// app.
///
/// <p>See
/// https://developer.android.com/google/play/integrity/verdict#token-format.
///
/// The string returned here is owned by the API, and the pointer will be valid
/// until the corresponding IntegrityTokenResponse is freed by calling
/// IntegrityTokenResponse_destroy().
/// @param response The IntegrityTokenResponse specifying the asynchronous
/// operation.
/// @return A token which contains the response for the integrity related
/// enquiries.
const char* IntegrityTokenResponse_getToken(IntegrityTokenResponse* response);

/// Checks if the error associated with a given IntegrityTokenResponse is
/// remediable.
///
/// An error is considered remediable if the user can potentially fix the issue
/// by taking action through a dialog shown by the Integrity API. This function
/// helps determine if calling the IntegrityManager_showDialog() is appropriate.
///
/// The function's return value indicates the status of the check operation
/// itself. The boolean result of whether the error is remediable is returned
/// via the 'out_is_remediable' output parameter.
///
/// For more details on error remediation, please see the Play Integrity API
/// documentation:
/// https://developer.android.com/google/play/integrity/remediation
///
/// @param response The IntegrityTokenResponse to check. Must not be NULL.
/// @param out_is_remediable Output parameter to receive the boolean result.
///                          Must not be NULL. Set to true if the error is
///                          remediable, false otherwise. This value is only
///                          meaningful if the function returns
///                          INTEGRITY_NO_ERROR.
/// @return INTEGRITY_NO_ERROR if the check was performed successfully.
///         An IntegrityErrorCode value indicating an error during the check
///         itself (e.g., invalid arguments like NULL pointers).
/// @see IntegrityTokenResponse_getStatus
IntegrityErrorCode IntegrityTokenResponse_getIsRemediable(
    IntegrityTokenResponse* response, bool* out_is_remediable);

/// Creates a new IntegrityTokenRequest opaque struct.
/// @param out_request An out parameter for receiving the result.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that the out parameter shouldn't be used.
/// @see IntegrityTokenRequest_destroy
IntegrityErrorCode IntegrityTokenRequest_create(
    IntegrityTokenRequest** out_request);

/// Sets the nonce in an IntegrityTokenRequest with a given string.
///
/// <p>It must be base64 encoded in web-safe no-wrap form.
///
/// <p>See https://developer.android.com/google/play/integrity/verdict#nonce
/// for details about the nonce requirements and recommendations.
///
/// @param request The IntegrityTokenRequest for which to set token.
/// @param nonce The nonce for the request.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that this operation has failed.
IntegrityErrorCode IntegrityTokenRequest_setNonce(
    IntegrityTokenRequest* request, const char* nonce);

/// Sets the cloud project number to link to the integrity token.
///
/// <p>This field is required for <a
/// href="https://developer.android.com/google/play/integrity/setup#apps-exclusively-distributed-outside-google-play">
/// apps exclusively distributed outside of Google Play</a> and <a
/// href="https://developer.android.com/google/play/integrity/setup#sdks">SDKs</a>.
/// For apps distributed on Google Play, the cloud project number is configured
/// in the Play Console and need not be set on the request.
///
/// <p>Cloud project number can be found in Project info in your Google Cloud
/// Console for the cloud project where Play Integrity API is enabled.
///
/// <p>Calls to <a
/// href="https://developer.android.com/google/play/integrity/verdict#decrypt-verify-google-servers">
/// decrypt the token on Google's server</a> must be authenticated using the
/// cloud account that was linked to the token in this request.
///
/// @param request The IntegrityTokenRequest to set cloudProjectNumber.
/// @param cloudProjectNumber The cloudProjectNumber for the request.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that this operation has failed.
IntegrityErrorCode IntegrityTokenRequest_setCloudProjectNumber(
    IntegrityTokenRequest* request, int64_t cloudProjectNumber);

/// Displays a dialog to the user. This method can only be called once per
/// Integrity API response.
/// @param token_response The IntegrityTokenResponse for which to show the
/// dialog.
/// @param android_activity The Android Activity to show the dialog on.
/// @param type_code determines which Integrity Dialog type should be shown. See
/// https://developer.android.com/google/play/integrity/reference/com/google/android/play/core/integrity/model/IntegrityDialogTypeCode
/// for the supported types.
/// @return A IntegrityErrorCode representing the result of the operation.
/// @see IntegrityTokenResponse_getDialogResponseCode
/// @deprecated Use IntegrityManager_showDialog() instead.
[[deprecated(
    "Deprecated in favor of IntegrityManager_showDialog(), which offers the "
    "additional ability to show dialogs to fix certain errors encountered "
    "during Integrity API requests.")]]
IntegrityErrorCode IntegrityTokenResponse_showDialog(
    IntegrityTokenResponse* token_response, jobject android_activity,
    int type_code);

/// Gets the response code for the dialog shown by
/// IntegrityTokenResponse_showDialog.
/// @param token_response The IntegrityTokenResponse for which to get status.
/// @param out_response_code An out parameter for receiving the
/// IntegrityDialogResponseCode. This is set if the call to
/// IntegrityTokenResponse_showDialog was successful.
/// @return INTEGRITY_NO_ERROR if IntegrityTokenResponse_showDialog was
/// successful; any other value indicates an error that has occurred while
/// showing the dialog or requesting the dialog response code.
/// @deprecated Use IntegrityManager_showDialog() to show dialogs and
/// IntegrityDialogResponse_getResponseCode() to get the response code instead.
[[deprecated(
    "Use IntegrityManager_showDialog() to show dialogs and "
    "IntegrityDialogResponse_getResponseCode() to get the response code.")]]
IntegrityErrorCode IntegrityTokenResponse_getDialogResponseCode(
    IntegrityTokenResponse* token_response,
    IntegrityDialogResponseCode* out_response_code);

/// Releases the specified IntegrityTokenRequest and any references it holds.
/// @param request The request to free.
void IntegrityTokenRequest_destroy(IntegrityTokenRequest* request);

/// Releases the specified IntegrityTokenResponse and any references it holds.
/// @param response The response to free.
void IntegrityTokenResponse_destroy(IntegrityTokenResponse* response);

/// Creates a new IntegrityDialogRequest opaque struct.
/// @param out_request An out parameter for receiving the result.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that the out parameter shouldn't be used.
/// @see IntegrityDialogRequest_destroy
IntegrityErrorCode IntegrityDialogRequest_create(
    IntegrityDialogRequest** out_request);

/// Sets the Android Activity to show the dialog on.
/// @param request The IntegrityDialogRequest for which to set the activity.
/// @param android_activity The Android Activity to show the dialog on.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that this operation has failed.
IntegrityErrorCode IntegrityDialogRequest_setActivity(
    IntegrityDialogRequest* request, jobject android_activity);

/// Sets the type of the dialog to show.
/// @param request The IntegrityDialogRequest for which to set the type.
/// @param type_code determines which Integrity Dialog type should be shown. See
/// https://developer.android.com/google/play/integrity/reference/com/google/android/play/core/integrity/model/IntegrityDialogTypeCode
/// for the supported types.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that this operation has failed.
IntegrityErrorCode IntegrityDialogRequest_setTypeCode(
    IntegrityDialogRequest* request, int type_code);

/// Associates an IntegrityTokenResponse generated from a
/// IntegrityManager_requestIntegrityToken() with an IntegrityDialogRequest.
///
/// This is required because a dialog can only be requested after an
/// integrity token request has been made.
///
/// @param request The IntegrityDialogRequest for which to set the integrity
/// response.
/// @param token_response The IntegrityTokenResponse to associate with the
/// dialog request.
/// @return An IntegrityErrorCode, which if not INTEGRITY_NO_ERROR indicates
/// that this operation has failed.
IntegrityErrorCode IntegrityDialogRequest_setIntegrityTokenResponse(
    IntegrityDialogRequest* request, IntegrityTokenResponse* token_response);

/// Releases the specified IntegrityDialogRequest and any references it holds.
/// @param request The request to free.
void IntegrityDialogRequest_destroy(IntegrityDialogRequest* request);

/// Retrieves the current status and result of an IntegrityManager_showDialog()
/// operation.
///
/// This function can be used to poll for the completion of a call to
/// IntegrityManager_showDialog(). The function does not make any JNI calls,
/// hence can be called every frame.
///
/// @param response The IntegrityDialogResponse for which to get status.
/// @param out_response_code An out parameter for receiving the
/// IntegrityDialogResponseCode.
/// @return INTEGRITY_NO_ERROR if the poll operation succeeded and the response
/// code was retrieved successfully; any other value indicates an error, which
/// could have occurred either while showing the dialog or while retrieving the
/// response code.
IntegrityErrorCode IntegrityDialogResponse_getResponseCode(
    IntegrityDialogResponse* response,
    IntegrityDialogResponseCode* out_response_code);

/// Releases the specified IntegrityDialogResponse and any references it holds.
/// @param response The response to free.
void IntegrityDialogResponse_destroy(IntegrityDialogResponse* response);

/// Creates a new PrepareIntegrityTokenRequest opaque struct.
/// @param out_request An out parameter for receiving the result.
/// @return STANDARD_INTEGRITY_NO_ERROR if initialized successfully; any other
/// value indicates that an error has occurred and the out parameter shouldn't
/// be used.
/// @see PrepareIntegrityTokenRequest_destroy
StandardIntegrityErrorCode PrepareIntegrityTokenRequest_create(
    PrepareIntegrityTokenRequest** out_request);

/// Sets the given cloud project number in PrepareIntegrityTokenRequest.
/// This method should be called after initialising the request via
/// PrepareIntegrityTokenRequest_create method.
/// @param request A PrepareIntegrityTokenRequest for which to set the cloud
/// project number.
/// @param cloud_project_number The cloud project number.
/// @return STANDARD_INTEGRITY_NO_ERROR on success; any other
/// value indicates that an error has occurred due to invalid arguments.
StandardIntegrityErrorCode PrepareIntegrityTokenRequest_setCloudProjectNumber(
    PrepareIntegrityTokenRequest* request, int64_t cloud_project_number);

/// Releases the specified PrepareIntegrityTokenRequest and any references it
/// holds.
/// @param request A PrepareIntegrityTokenRequest to free.
void PrepareIntegrityTokenRequest_destroy(
    PrepareIntegrityTokenRequest* request);

/// Initialize the Standard Integrity Manager, making the other methods
/// available to call.
///
/// In case of failure, the Standard Integrity API is unavailable, and there
/// will be an error in logcat. The most common reason for failure is that the
/// PlayCore AAR is missing or some of its classes/methods weren't retained by
/// ProGuard.
/// @param jvm The app's single JavaVM. For example, from ANativeActivity's "vm"
/// field.
/// @param android_context An Android Context. For example, from
/// ANativeActivity's "clazz" field.
/// @return STANDARD_INTEGRITY_NO_ERROR if initialization succeeded, or an error
/// on failure.
/// @see StandardIntegrityManager_destroy
StandardIntegrityErrorCode StandardIntegrityManager_init(
    JavaVM* jvm, jobject android_context);

/// Asynchronously prepares the integrity token and makes it available for
/// requesting via StandardIntegrityTokenProvider. This method can be called
/// from time to time to refresh the resulting StandardIntegrityTokenProvider.
/// Note that this API makes a call to Google servers and hence
/// requires a network connection.
///
/// Note that the API is in beta mode.
///
/// @param request The request containing the cloud project number.
/// @param out_provider An out parameter for receiving the token provider.
/// @return STANDARD_INTEGRITY_NO_ERROR if request started successfully; any
/// other value indicates that an error has occurred and the out parameter
/// shouldn't be used.
/// @see StandardIntegrityTokenProvider_destroy
StandardIntegrityErrorCode StandardIntegrityManager_prepareIntegrityToken(
    PrepareIntegrityTokenRequest* request,
    StandardIntegrityTokenProvider** out_provider);

/// Initiates an asynchronous operation to show a dialog to the user.
///
/// Use StandardIntegrityDialogResponse_getResponseCode() with the returned
/// `out_response` object to poll for the final result of the operation.
///
/// @param request The StandardIntegrityDialogRequest which contains all the
/// information required to show the dialog.
/// @param out_response An out parameter for receiving the result of the dialog
/// request. This is set if the call to StandardIntegrityManager_showDialog was
/// successful.
/// @return STANDARD_INTEGRITY_NO_ERROR if StandardIntegrityManager_showDialog
/// was successful; any other value indicates an error that has occurred while
/// requesting the dialog response code.
StandardIntegrityErrorCode StandardIntegrityManager_showDialog(
    StandardIntegrityDialogRequest* request,
    StandardIntegrityDialogResponse** out_response);

/// Frees up memory allocated for the Standard Integrity Manager. Does nothing
/// if StandardIntegrityManager_init() hasn't been called.
void StandardIntegrityManager_destroy();

/// Creates a new StandardIntegrityTokenRequest opaque struct.
/// @param out_request An out parameter for receiving the result.
/// @return STANDARD_INTEGRITY_NO_ERROR if initialized successfully; any other
/// value indicates that an error has occurred and the out parameter shouldn't
/// be used.
/// @see StandardIntegrityTokenRequest_destroy
StandardIntegrityErrorCode StandardIntegrityTokenRequest_create(
    StandardIntegrityTokenRequest** out_request);

/// Sets a request hash in a StandardIntegrityTokenRequest; the integrity token
/// will be bound to this request hash. It is recommended but not required.
/// @param request The StandardIntegrityTokenRequest for which to set the
/// request hash.
/// @param request_hash A request hash to bind the integrity token to.
/// string.
/// @return STANDARD_INTEGRITY_NO_ERROR on success; any other
/// value indicates that an error has occurred due to invalid arguments.
StandardIntegrityErrorCode StandardIntegrityTokenRequest_setRequestHash(
    StandardIntegrityTokenRequest* request, const char* request_hash);

/// Sets a set of verdicts that should be opted out when requesting the token.
/// Any verdicts specified here will be unevaluated.
/// @param request The StandardIntegrityTokenRequest for which to set the
/// verdict opt out.
/// @param verdict_opt_out A set of integrity token verdicts that should be
/// opted-out. See
/// https://developer.android.com/google/play/integrity/reference/com/google/android/play/core/integrity/model/StandardIntegrityVerdictOptOut.html
/// for more information about the supported codes for opting out from verdicts.
/// set<int>.
/// @return STANDARD_INTEGRITY_NO_ERROR on success; any other
/// value indicates that an error has occurred due to invalid arguments.
StandardIntegrityErrorCode StandardIntegrityTokenRequest_setVerdictOptOut(
    StandardIntegrityTokenRequest* request, std::set<int> verdict_opt_out);

/// Releases the specified StandardIntegrityTokenRequest and any references it
/// holds.
/// @param request A StandardIntegrityTokenRequest to free.
void StandardIntegrityTokenRequest_destroy(
    StandardIntegrityTokenRequest* request);

/// Gets the status of an ongoing
/// StandardIntegrityManager_prepareIntegrityToken() asynchronous operation.
/// @param provider The StandardIntegrityTokenProvider for which to get status.
/// @param out_status An out parameter for receiving the
/// IntegrityResponseStatus.
/// @return STANDARD_INTEGRITY_NO_ERROR if the request is successful or in
/// progress; any other value indicates an error that has occurred while
/// requesting token provider.
/// @see StandardIntegrityTokenProvider_getIsRemediable
StandardIntegrityErrorCode StandardIntegrityTokenProvider_getStatus(
    StandardIntegrityTokenProvider* provider,
    IntegrityResponseStatus* out_status);

/// Checks if an error that occurred during the
/// StandardIntegrityManager_prepareIntegrityToken() operation is remediable.
///
/// An error is considered remediable if the user can potentially fix the
/// underlying issue by taking action through a dialog shown by the Integrity
/// API. This function helps determine if calling the
/// StandardIntegrityManager_showDialog() is appropriate.
///
/// The function's return value indicates the status of the check operation
/// itself. The boolean result of whether the error is remediable is returned
/// via the 'out_is_remediable' output parameter.
///
/// For more details on error remediation, please see the Play Integrity API
/// documentation:
/// https://developer.android.com/google/play/integrity/remediation
///
/// @param provider The StandardIntegrityTokenProvider for which to check. Must
/// not be NULL.
/// @param out_is_remediable Output parameter to receive the boolean result.
///                          Must not be NULL. Set to true if the error is
///                          remediable, false otherwise. This value is only
///                          meaningful if the function returns
///                          STANDARD_INTEGRITY_NO_ERROR.
/// @return STANDARD_INTEGRITY_NO_ERROR if the check was performed successfully.
///         An IntegrityErrorCode value indicating an error during the check
///         itself (e.g., invalid arguments like NULL pointers).
/// @see StandardIntegrityTokenProvider_getStatus
/// @see StandardIntegrityDialogRequest_setStandardIntegrityTokenProvider
StandardIntegrityErrorCode StandardIntegrityTokenProvider_getIsRemediable(
    StandardIntegrityTokenProvider* provider, bool* out_is_remediable);

/// Asynchronously generates and returns a token for integrity-related
/// enquiries. This must be called after
/// StandardIntegrityManager_prepareIntegrityToken completes.
///
/// Note that the API is in beta mode.
///
/// @param provider A StandardIntegrityTokenProvider used to request token.
/// @param request A StandardIntegrityTokenRequest containing an optional
/// request hash.
/// @param out_token An out parameter for receiving the result.
/// @return STANDARD_INTEGRITY_NO_ERROR if the token request was initiated
/// successfully; any other value indicates that an error has occurred and the
/// out parameter shouldn't be used.
/// @see StandardIntegrityToken_destroy
StandardIntegrityErrorCode StandardIntegrityTokenProvider_request(
    StandardIntegrityTokenProvider* provider,
    StandardIntegrityTokenRequest* request, StandardIntegrityToken** out_token);

/// Releases the specified StandardIntegrityTokenProvider and any references it
/// holds.
/// @param provider The provider object to free.
void StandardIntegrityTokenProvider_destroy(
    StandardIntegrityTokenProvider* provider);

/// Gets the status of an ongoing StandardIntegrityTokenProvider_request
/// asynchronous operation.
/// @param token The StandardIntegrityToken for which to get status.
/// @param out_status An out parameter for receiving the
/// IntegrityResponseStatus.
/// @return STANDARD_INTEGRITY_NO_ERROR if the request is successful or in
/// progress; any other value indicates an error that has occurred while
/// requesting token.
StandardIntegrityErrorCode StandardIntegrityToken_getStatus(
    StandardIntegrityToken* token, IntegrityResponseStatus* out_status);

/// Gets the token retrieved by a completed
/// StandardIntegrityTokenProvider_request asynchronous operation, returns null
/// pointer otherwise. The string returned here is owned by the API, and the
/// pointer will be valid until the corresponding StandardIntegrityToken is
/// freed by calling StandardIntegrityToken_destroy.
/// @param token A StandardIntegrityToken response to retrieve token from.
/// @return A token which contains the response for the integrity related
/// enquiries.
const char* StandardIntegrityToken_getToken(StandardIntegrityToken* token);

/// Displays a dialog to the user. This method can only be called once per
/// Integrity API response.
/// @param token The StandardIntegrityToken for which to show the dialog.
/// @param android_activity The Android Activity to show the dialog on.
/// @param typeCode determines which Integrity Dialog type should be shown. See
/// https://developer.android.com/google/play/integrity/reference/com/google/android/play/core/integrity/model/IntegrityDialogTypeCode
/// for the supported types.
/// @return A StandardIntegrityErrorCode representing the result of the
/// operation.
/// @see StandardIntegrityToken_getDialogResponseCode
/// @deprecated Use StandardIntegrityManager_showDialog() instead.
[[deprecated(
    "Deprecated in favor of StandardIntegrityManager_showDialog(), which "
    "offers the additional ability to show dialogs to fix certain errors "
    "encountered during Integrity API requests.")]]
StandardIntegrityErrorCode StandardIntegrityToken_showDialog(
    StandardIntegrityToken* token, jobject android_activity, int typeCode);

/// Gets the response code for the dialog shown by
/// StandardIntegrityToken_showDialog.
/// @param token The StandardIntegrityToken for which to get status.
/// @param out_response_code An out parameter for receiving the
/// IntegrityDialogResponseCode. This is set if the call to
/// StandardIntegrityToken_showDialog was successful.
/// @return STANDARD_INTEGRITY_NO_ERROR if StandardIntegrityToken_showDialog was
/// successful; any other value indicates an error that has occurred while
/// showing the dialog or requesting the dialog response code.
/// @deprecated Use StandardIntegrityManager_showDialog() to show dialogs and
/// StandardIntegrityDialogResponse_getResponseCode() to get the response code
/// instead.
[[deprecated(
    "Use StandardIntegrityManager_showDialog() to show dialogs and "
    "IntegrityDialogResponse_getResponseCode() to get the response code.")]]
StandardIntegrityErrorCode StandardIntegrityToken_getDialogResponseCode(
    StandardIntegrityToken* token,
    IntegrityDialogResponseCode* out_response_code);

/// Checks if the error associated with a given StandardIntegrityToken is
/// remediable.
///
/// An error is considered remediable if the user can potentially fix the
/// underlying issue by taking action through a dialog shown by the Integrity
/// API. This function helps determine if calling the
/// StandardIntegrityManager_showDialog() is appropriate.
///
/// The function's return value indicates the status of the check operation
/// itself. The boolean result of whether the error is remediable is returned
/// via the 'out_is_remediable' output parameter.
///
/// For more details on error remediation, please see the Play Integrity API
/// documentation:
/// https://developer.android.com/google/play/integrity/remediation
///
/// @param token The StandardIntegrityToken for which to check. Must not be
/// NULL.
/// @param out_is_remediable Output parameter to receive the boolean result.
///                          Must not be NULL. Set to true if the error is
///                          remediable, false otherwise. This value is only
///                          meaningful if the function returns
///                          STANDARD_INTEGRITY_NO_ERROR.
/// @return STANDARD_INTEGRITY_NO_ERROR if the check was performed successfully.
///         An IntegrityErrorCode value indicating an error during the check
///         itself (e.g., invalid arguments like NULL pointers).
/// @see StandardIntegrityToken_getStatus
StandardIntegrityErrorCode StandardIntegrityToken_getIsRemediable(
    StandardIntegrityToken* token, bool* out_is_remediable);

/// Releases the specified StandardIntegrityToken and any references it holds.
/// @param token A StandardIntegrityToken response to free.
void StandardIntegrityToken_destroy(StandardIntegrityToken* token);

/// Creates a new StandardIntegrityDialogRequest opaque struct.
/// @param out_request An out parameter for receiving the result.
/// @return STANDARD_INTEGRITY_NO_ERROR if initialized successfully; any other
/// value indicates that an error has occurred and the out parameter shouldn't
/// be used.
/// @see StandardIntegrityDialogRequest_destroy
StandardIntegrityErrorCode StandardIntegrityDialogRequest_create(
    StandardIntegrityDialogRequest** out_request);

/// Sets the Android Activity to show the dialog on.
/// @param request The StandardIntegrityDialogRequest for which to set the
/// activity.
/// @param android_activity The Android Activity to show the dialog on.
/// @return An StandardIntegrityErrorCode, which if not
/// STANDARD_INTEGRITY_NO_ERROR indicates that this operation has failed.
StandardIntegrityErrorCode StandardIntegrityDialogRequest_setActivity(
    StandardIntegrityDialogRequest* request, jobject android_activity);

/// Sets the type of the dialog to show.
/// @param request The StandardIntegrityDialogRequest for which to set the type.
/// @param type_code determines which Integrity Dialog type should be shown. See
/// https://developer.android.com/google/play/integrity/reference/com/google/android/play/core/integrity/model/IntegrityDialogTypeCode
/// for the supported types.
/// @return An StandardIntegrityErrorCode, which if not
/// STANDARD_INTEGRITY_NO_ERROR indicates that this operation has failed.
StandardIntegrityErrorCode StandardIntegrityDialogRequest_setTypeCode(
    StandardIntegrityDialogRequest* request, int type_code);

/// Associates a StandardIntegrityToken response from a
/// StandardIntegrityTokenProvider_request() with a
/// StandardIntegrityDialogRequest.
///
/// Note that calling this method automatically unsets any previous
/// StandardIntegrityTokenProvider that may have been attached to the request
/// via StandardIntegrityDialogRequest_setStandardIntegrityTokenProvider(). This
/// is because an integrity dialog request can only be associated with one
/// type of underlying integrity issue.
///
/// @param request The IntegrityDialogRequest for which to set the integrity
/// response.
/// @param token The StandardIntegrityToken to associate with the dialog
/// request.
/// @return An StandardIntegrityErrorCode, which if not
/// STANDARD_INTEGRITY_NO_ERROR indicates that this operation has failed.
StandardIntegrityErrorCode
StandardIntegrityDialogRequest_setStandardIntegrityToken(
    StandardIntegrityDialogRequest* request, StandardIntegrityToken* token);

/// Associates a StandardIntegrityTokenProvider response from a
/// StandardIntegrityManager_prepareIntegrityToken() call with a
/// StandardIntegrityDialogRequest. This is typically used when constructing a
/// dialog request to resolve certain errors that may occur during the
/// StandardIntegrityManager_prepareIntegrityToken() call.
///
/// For more details on error remediation, please see the Play Integrity API
/// documentation:
/// https://developer.android.com/google/play/integrity/remediation
///
/// Note that calling this method automatically unsets any previous
/// StandardIntegrityToken that may have been attached to the request via
/// StandardIntegrityDialogRequest_setStandardIntegrityToken(). This is because
/// an integrity dialog request can only be associated with one type of
/// underlying integrity issue.
///
/// @param request The IntegrityDialogRequest for which to set the integrity
/// response.
/// @param provider The StandardIntegrityTokenProvider to associate with the
/// dialog request.
/// @return An StandardIntegrityErrorCode, which if not
/// STANDARD_INTEGRITY_NO_ERROR indicates that this operation has failed.
/// @see StandardIntegrityTokenProvider_getIsRemediable
StandardIntegrityErrorCode
StandardIntegrityDialogRequest_setStandardIntegrityTokenProvider(
    StandardIntegrityDialogRequest* request,
    StandardIntegrityTokenProvider* provider);

/// Releases the specified StandardIntegrityDialogRequest and any references it
/// holds.
/// @param request The request to free.
void StandardIntegrityDialogRequest_destroy(
    StandardIntegrityDialogRequest* request);

/// Retrieves the current status and result of a
/// StandardIntegrityManager_showDialog() operation.
///
/// This function is used to poll the result of an asynchronous dialog request
/// initiated by StandardIntegrityManager_showDialog(). It does not perform any
/// JNI calls, hence it is safe and efficient to call every frame.
///
/// @param response The response object returned by
/// StandardIntegrityManager_showDialog().
/// @param out_response_code An output parameter for receiving the
/// IntegrityDialogResponseCode.
/// @return STANDARD_INTEGRITY_NO_ERROR if the poll operation succeeded and the
/// response code was retrieved successfully; any other value indicates an
/// error, which could have occurred either while showing the dialog or while
/// retrieving the response code.
/// @see StandardIntegrityDialogResponse_destroy
StandardIntegrityErrorCode StandardIntegrityDialogResponse_getResponseCode(
    StandardIntegrityDialogResponse* response,
    IntegrityDialogResponseCode* out_response_code);

/// Releases the specified StandardIntegrityDialogResponse and any references it
/// holds.
/// @param response The response to free.
void StandardIntegrityDialogResponse_destroy(
    StandardIntegrityDialogResponse* response);

/// @}

#ifdef __cplusplus
};  // extern "C"
#endif

#endif  // PLAY_INTEGRITY_H_
