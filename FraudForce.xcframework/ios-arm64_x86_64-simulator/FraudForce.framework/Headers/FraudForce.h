//
//  FraudForce.h
//  libiovation
//
//  Copyright (c) 2010-2021 iovation, Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
@protocol FraudForceDelegate;

/*!
 * @header
 *
 * @brief iovation FraudForce SDK for iOS
 *
 * iovation identifies devices through information collected by this SDK,
 * which runs on an end user’s iOS device. FraudForce schedules and runs
 * tasks in an asynchronous queue that collect the data necessary to generate
 * a blackbox containing details about the device. This blackbox must then be
 * transmitted to your servers to be used in a reputation check (for example a
 * @p CheckTransactionDetails call).
 *
 * @version 5.10.0
 * @copyright 2010-2021 iovation, Inc. All rights reserved.
 *
 * iovation hereby grants to Client a nonexclusive, limited, non-transferable,
 * revocable and non-sublicensable license to install, use, copy and
 * distribute the FraudForce SDK solely as necessary to use the the iovation
 * Global Device Intelligence Platform from within software created and
 * distributed by Client, pursuant to the
 * <a href="https://help.iovation.com/Downloads/iovation_SDK_License">License</a>
 * and Service Agreement between iovation and Client.
 *
 */
@interface FraudForce : NSObject

/*!
 * Starts the device inspector and returns. The inspector runs asynchronously on
 * its own thread, thereby minimizing the impact on the responsiveness of your
 * app. This method should be called in the @p -applicationDidBecomeActive:
 * method of your app delegate.
 *
 * @code
 * - (void)applicationDidBecomeActive:(UIApplication *)app
 * {
 *     [FraudForce start];
 * }
 * @endcode
 *
 * @since v4.0.0
 *
 */
+ (void)start;

/*!
 * Schedules the device inspector to start after the specified delay. The
 * inspector runs asynchronously on its own thread, thereby minimizing the
 * impact on the responsiveness of your app.This method should be called in the
 * @p -applicationDidBecomeActive: method of your app delegate.

 *
 * @code
 * - (void)applicationDidBecomeActive:(UIApplication *)app
 * {
 *     [FraudForce startAFterDelay:10.0];
 * }
 * @endcode
 *
 * @since v4.0.0
 *
 * @param delay The interval to delay before starting the inspector, in seconds.
 *
 */
+ (void)startAfterDelay:(NSTimeInterval)delay;

/*!
 * Install a delegate object that is queried to determine certain behaviors of 
 * the FraudForce SDK. Setting a delegate is optional. Sensible defaults will be 
 * used in the absence of a delegate.
 *
 * @since v5.0.0
 *
 */
#if __has_feature(nullability)
+ (void)delegation:(nullable id<FraudForceDelegate>)delegate;
#else
+ (void)delegation:(id<FraudForceDelegate>)delegate;
#endif

/*!
 * Marshalls information about the device and returns an obfuscated string, or
 * blackbox, containing this information.
 *
 * @note The blackbox returned from @p bb should never be empty. An empty
 * blackbox indicates that the protection offered by the system may have been
 * compromised.
 *
 * @since v4.0.0
 *
 * @return An NSString representing a blackbox containing obfuscated device information.
 *
 */
#if __has_feature(nullability)
+ (nonnull NSString *)blackbox;
#else
+ (NSString *)blackbox;
#endif

@end

/*!
 * Declares the delegate methods that the FraudForce SDK will utilize to allow for subscriber control
 * over select SDK behaviors.
 *
 * @since v5.0.0
 *
 */
@protocol FraudForceDelegate <NSObject>

/*!
 * Authorizes limited network access during blackbox generation to enable additional data collection.
 * If this method returns NO or is not implemented then the SDK will not make network calls.
 *
 * @since v5.0.0
 *
 */
- (BOOL)shouldEnableNetworkCalls;

/*!
 * Authorizes the SDK to collect location data during blackbox generation.
 * If this method returns NO, the SDK will not collect location data.
 * If this method is not implemented, location collection defaults to YES (provided OS permissions are granted).
 *
 * @since v5.10.0
 *
 */
@optional
- (BOOL)shouldEnableLocationCollection;

@end
