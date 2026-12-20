#pragma once

int createSemaphore();

bool lockSemaphore(int semId);

bool unlockSemaphore(int semId);

bool removeSemaphore(int semId);