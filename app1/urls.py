from django.urls import path
from .views import *

urlpatterns = [
    path('', home, name='home'),

    # ---------------- USER ROUTES ----------------
    path('user-signup/', user_signup, name='user_signup'),
    path('user-login/', user_login, name='user_login'),

    # ---------------- VENDOR ROUTES ----------------
    path('vendor-signup/', vendor_signup, name='vendor_signup'),
    path('vendor-login/', vendor_login, name='vendor_login'),
    path('products_vendor/', add_product, name='products_vendor'),   # Vendor adds products

    # ---------------- SHOPPING ROUTES ----------------
    path('product_list/', product_list, name='product_list'),  # Visible to users
    path('add_to_cart/<int:product_id>/', add_to_cart, name='add_to_cart'),
    path('checkout/', checkout, name='checkout'),
    path('orders/', order_history, name='order_history'),
    path('cancel_order/<int:order_id>/', cancel_order, name='cancel_order'),

    # ---------------- LOGOUT ----------------
    path('logout/', logout_view, name='logout'),
]
