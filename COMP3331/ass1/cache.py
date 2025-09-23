"""
    Cache component for Assignment 1
    Python 3
    coding: utf-8

    Author: Louie Tianle Gu (z5419487)
"""

class Cache(object):
    def __init__(self, max_object_size, max_cache_size):
        self.max_object_size = max_object_size
        self.max_cache_size = max_cache_size

    def hit(self, address):
        return False