#pragma once

#ifndef ARD_HG_COMM_CANARD_H
#define ARD_HG_COMM_CANARD_H

#include "ard_inc/vendor/libcanard/canard.h"
#include "ard_inc/vendor/o1heap/o1heap.h"

void* memAllocFun(CanardInstance* const canard, const size_t amount) {
	(void)canard; // not sure what this does, but its in the example docs
	// do whatever
	// docs suggest:
	return o1heapAllocate(my_allocator, amount);
}

void memFreeFun(CanardInstance* const canard, void* const pointer) {
	(void)canard;
	// docs suggest:
	o1heapFree(my_allocator, pointer);
	return;
}

void ard_comm_canard_testfun(void) {


	// Some sections copied directly from example docs
	CanardInstance canard = canardInit(&memAllocFun, &memFreeFun);
	canard.node_id = 33; // can be setup later if required
	// 100 may be too large for our application (ie limited memory)
	CanardTxQueue queue = canardTxInit(
			100,                 // Limit the size of the queue at 100 frames.
			CANARD_MTU_CAN_FD   // Set MTU = 64 bytes. There is also CANARD_MTU_CAN_CLASSIC.
	);

	// from docs (publish message to CAN bus):
	static uint8_t my_message_transfer_id;  // Must be static or heap-allocated to retain state between calls.
	const CanardTransferMetadata transfer_metadata = {
	    .priority       = CanardPriorityNominal,
	    .transfer_kind  = CanardTransferKindMessage,
	    .port_id        = 1234,                       // This is the subject-ID.
	    .remote_node_id = CANARD_NODE_ID_UNSET,       // Messages cannot be unicast, so use UNSET.
	    .transfer_id    = my_message_transfer_id,
	};
	++my_message_transfer_id;  // The transfer-ID shall be incremented after every transmission on this subject.
	int32_t result = canardTxPush(&queue,               // Call this once per redundant CAN interface (queue).
	                              &canard,
	                              tx_deadline_usec,     // Zero if transmission deadline is not limited.
	                              &transfer_metadata,
	                              47,                   // Size of the message payload (see Nunavut transpiler).
	                              "\x2D\x00" "Sancho, it strikes me thou art in great fear.");
	if (result < 0)
	{
	    // An error has occurred: either an argument is invalid, the TX queue is full, or we've run out of memory.
	    // It is possible to statically prove that an out-of-memory will never occur for a given application if the
	    // heap is sized correctly; for background, refer to the Robson's Proof and the documentation for O1Heap.
	}

	for (const CanardTxQueueItem* ti = NULL; (ti = canardTxPeek(&queue)) != NULL;)  // Peek at the top of the queue.
	{
	    if ((0U == ti->tx_deadline_usec) || (ti->tx_deadline_usec > getCurrentMicroseconds()))  // Check the deadline.
	    {
	        if (!pleaseTransmit(ti))               // Send the frame over this redundant CAN iface.
	        {
	            break;                             // If the driver is busy, break and retry later.
	        }
	    }
	    // After the frame is transmitted or if it has timed out while waiting, pop it from the queue and deallocate:
	    canard.memory_free(&canard, canardTxPop(&queue, ti));
	}

	// from docs (subscribe to specific messages):
	CanardRxSubscription heartbeat_subscription;
	(void) canardRxSubscribe(&canard,   // Subscribe to messages uavcan.node.Heartbeat.
	                         CanardTransferKindMessage,
	                         7509,      // The fixed Subject-ID of the Heartbeat message type (see DSDL definition).
	                         16,        // The extent (the maximum possible payload size) provided by Nunavut.
	                         CANARD_DEFAULT_TRANSFER_ID_TIMEOUT_USEC,
	                         &heartbeat_subscription);

	CanardRxSubscription my_service_subscription;
	(void) canardRxSubscribe(&canard,   // Subscribe to an arbitrary service response.
	                         CanardTransferKindResponse,  // Specify that we want service responses, not requests.
	                         123,       // The Service-ID whose responses we will receive.
	                         1024,      // The extent (see above).
	                         CANARD_DEFAULT_TRANSFER_ID_TIMEOUT_USEC,
	                         &my_service_subscription);


	// from docs (generate hardware CAN masks based upon subsribed messages):
	// Generate an acceptance filter to receive only uavcan.node.Heartbeat.1.0 messages (fixed port-ID 7509):
	CanardFilter heartbeat_config = canardMakeFilterForSubject(7509);
	// And to receive only uavcan.register.Access.1.0 service transfers (fixed port-ID 384):
	CanardFilter register_access_config = canardMakeFilterForService(384, ins.node_id);

	// You can also combine the two filter configurations into one (may also accept irrelevant messages).
	// This allows consolidating a large set of configurations to fit the number of hardware filters.
	// For more information on the optimal subset of configurations to consolidate to minimize wasted CPU,
	// see the Cyphal specification.
	CanardFilter combined_config =
	        canardConsolidateFilters(&heartbeat_config, &register_access_config);
	configureHardwareFilters(combined_config.extended_can_id, combined_config.extended_mask);



	// from docs (read message from CAN bus):

	CanardRxTransfer transfer;
	const int8_t result = canardRxAccept(&canard,
	                                     rx_timestamp_usec,          // When the frame was received, in microseconds.
	                                     &received_frame,            // The CAN frame received from the bus.
	                                     redundant_interface_index,  // If the transport is not redundant, use 0.
	                                     &transfer,
	                                     NULL);
	if (result < 0)
	{
	    // An error has occurred: either an argument is invalid or we've ran out of memory.
	    // It is possible to statically prove that an out-of-memory will never occur for a given application if
	    // the heap is sized correctly; for background, refer to the Robson's Proof and the documentation for O1Heap.
	    // Reception of an invalid frame is NOT an error.
	}
	else if (result == 1)
	{
	    processReceivedTransfer(redundant_interface_index, &transfer);  // A transfer has been received, process it.
	    canard.memory_free(&canard, transfer.payload);                  // Deallocate the dynamic memory afterwards.
	}
	else
	{
	    // Nothing to do.
	    // The received frame is either invalid or it's a non-last frame of a multi-frame transfer.
	    // Reception of an invalid frame is NOT reported as an error because it is not an error.
	}





}


#endif // ARD_HG_COMM_CANARD_H
