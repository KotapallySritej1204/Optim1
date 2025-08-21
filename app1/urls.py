from django.urls import path
from .views import *


urlpatterns = [
    path('',home,name = 'home'),
    path('product_list/', product_list, name='product_list'),
    path('add_to_cart/<int:product_id>/', add_to_cart, name='add_to_cart'),
    path('checkout/', checkout, name='checkout'),
    path('orders/', order_history, name='order_history'),
    path('cancel_order/<int:order_id>/', cancel_order, name='cancel_order'),
     path('user-login/', user_login, name='user_login'),
    path('vendor-login/', vendor_login, name='vendor_login'),
    path('logout/', logout_view, name='logout'),
    path('vendor-signup/', vendor_signup, name='vendor_signup'),
    path('user-signup/', user_signup, name='user_signup'),
    path('vendor-dashboard/', vendor_dashboard, name='vendor_dashboard'),
]