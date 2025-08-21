from django.contrib import admin
from .models import *

class VendorAdmin(admin.ModelAdmin):
    list_display=['username', 'store_name', 'email']
class ProductAdmin(admin.ModelAdmin):
    list_display=['title', 'vendor', 'price', 'category']
class OrderAdmin(admin.ModelAdmin):
    list_display=['username', 'product', 'timestamp']
class UserProfileAdmin(admin.ModelAdmin):
    list_display=['username', 'email']


admin.site.register(Vendor,VendorAdmin)
admin.site.register(Product,ProductAdmin)
admin.site.register(Order,OrderAdmin)
admin.site.register(UserProfile, UserProfileAdmin)
